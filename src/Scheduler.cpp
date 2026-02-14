#include "../include/Scheduler.h"
#include <iostream>
#include <iomanip>
#include <algorithm>

Scheduler::Scheduler(SchedulingAlgorithm algo, int quantum)
    : algorithm(algo), timeQuantum(quantum), currentTime(0),
      totalIdleTime(0), contextSwitches(0), running(false), currentTask(nullptr) {
    logFile.open("logs/scheduler.log");
}

Scheduler::~Scheduler() {
    if (logFile.is_open()) {
        logFile.close();
    }
}

void Scheduler::addTask(int id, int priority, int arrival, int burst) {
    auto task = std::make_shared<Task>(id, priority, arrival, burst);
    allTasks.push_back(task);
}

void Scheduler::addToReadyQueue(std::shared_ptr<Task> task) {
    task->setState(TaskState::READY);
    
    switch (algorithm) {
        case SchedulingAlgorithm::ROUND_ROBIN:
        case SchedulingAlgorithm::FCFS:
            readyQueue.push(task);
            break;
        case SchedulingAlgorithm::PRIORITY_PREEMPTIVE:
            priorityQueue.push(task);
            break;
        case SchedulingAlgorithm::SJF_PREEMPTIVE:
            sjfQueue.push(task);
            break;
    }
}

std::shared_ptr<Task> Scheduler::getNextTask() {
    std::shared_ptr<Task> task = nullptr;
    
    switch (algorithm) {
        case SchedulingAlgorithm::ROUND_ROBIN:
        case SchedulingAlgorithm::FCFS:
            if (!readyQueue.empty()) {
                task = readyQueue.front();
                readyQueue.pop();
            }
            break;
        case SchedulingAlgorithm::PRIORITY_PREEMPTIVE:
            if (!priorityQueue.empty()) {
                task = priorityQueue.top();
                priorityQueue = std::priority_queue<std::shared_ptr<Task>, 
                    std::vector<std::shared_ptr<Task>>, TaskComparator>();
                
                // Rebuild queue without the selected task
                std::vector<std::shared_ptr<Task>> temp;
                while (!priorityQueue.empty()) {
                    auto t = priorityQueue.top();
                    priorityQueue.pop();
                    if (t != task) temp.push_back(t);
                }
                for (auto& t : temp) priorityQueue.push(t);
            }
            break;
        case SchedulingAlgorithm::SJF_PREEMPTIVE:
            if (!sjfQueue.empty()) {
                task = sjfQueue.top();
                sjfQueue = std::priority_queue<std::shared_ptr<Task>, 
                    std::vector<std::shared_ptr<Task>>, SJFComparator>();
                
                std::vector<std::shared_ptr<Task>> temp;
                while (!sjfQueue.empty()) {
                    auto t = sjfQueue.top();
                    sjfQueue.pop();
                    if (t != task) temp.push_back(t);
                }
                for (auto& t : temp) sjfQueue.push(t);
            }
            break;
    }
    
    return task;
}

void Scheduler::contextSwitch(std::shared_ptr<Task> nextTask) {
    if (currentTask && currentTask != nextTask) {
        if (!currentTask->isCompleted()) {
            logEvent("Context switch: Task " + std::to_string(currentTask->getTaskId()) + 
                    " -> Task " + std::to_string(nextTask->getTaskId()));
            addToReadyQueue(currentTask);
        }
        contextSwitches++;
    }
    
    currentTask = nextTask;
    if (currentTask && !currentTask->isStarted()) {
        currentTask->setStartTime(currentTime);
    }
}

void Scheduler::checkArrivals() {
    for (auto& task : allTasks) {
        if (task->getArrivalTime() == currentTime && task->getState() == TaskState::READY) {
            logEvent("Task " + std::to_string(task->getTaskId()) + " arrived");
            addToReadyQueue(task);
        }
    }
}

void Scheduler::logEvent(const std::string& event) {
    std::string logMsg = "[Time " + std::to_string(currentTime) + "] " + event;
    std::cout << logMsg << std::endl;
    if (logFile.is_open()) {
        logFile << logMsg << std::endl;
    }
}

void Scheduler::run() {
    std::lock_guard<std::mutex> lock(schedulerMutex);
    running = true;
    
    logEvent("=== Scheduler Started: " + getAlgorithmName() + " ===");
    if (algorithm == SchedulingAlgorithm::ROUND_ROBIN) {
        logEvent("Time Quantum: " + std::to_string(timeQuantum));
    }
    
    // Sort tasks by arrival time
    std::sort(allTasks.begin(), allTasks.end(), 
        [](const auto& a, const auto& b) { return a->getArrivalTime() < b->getArrivalTime(); });
    
    int completedTasks = 0;
    int totalTasks = allTasks.size();
    
    while (completedTasks < totalTasks) {
        checkArrivals();
        
        // Preemption check for priority-based algorithms
        if (currentTask && !currentTask->isCompleted()) {
            if (algorithm == SchedulingAlgorithm::PRIORITY_PREEMPTIVE && !priorityQueue.empty()) {
                auto highestPriorityTask = priorityQueue.top();
                if (highestPriorityTask->getPriority() < currentTask->getPriority()) {
                    contextSwitch(highestPriorityTask);
                }
            } else if (algorithm == SchedulingAlgorithm::SJF_PREEMPTIVE && !sjfQueue.empty()) {
                auto shortestTask = sjfQueue.top();
                if (shortestTask->getRemainingTime() < currentTask->getRemainingTime()) {
                    contextSwitch(shortestTask);
                }
            }
        }
        
        // Get next task if no current task
        if (!currentTask || currentTask->isCompleted()) {
            auto nextTask = getNextTask();
            if (nextTask) {
                contextSwitch(nextTask);
                if (currentTask) {
                    currentTask->setState(TaskState::RUNNING);
                    logEvent("Running Task " + std::to_string(currentTask->getTaskId()) + 
                            " (Priority: " + std::to_string(currentTask->getPriority()) + 
                            ", Remaining: " + std::to_string(currentTask->getRemainingTime()) + ")");
                }
            }
        }
        
        // Execute current task
        if (currentTask && !currentTask->isCompleted()) {
            currentTask->setState(TaskState::RUNNING);
            
            int execTime = (algorithm == SchedulingAlgorithm::ROUND_ROBIN) ? 
                          std::min(timeQuantum, currentTask->getRemainingTime()) : 1;
            
            currentTask->execute(execTime);
            currentTime += execTime;
            
            if (currentTask->isCompleted()) {
                currentTask->setCompletionTime(currentTime);
                currentTask->calculateTurnaroundTime();
                logEvent("Task " + std::to_string(currentTask->getTaskId()) + " completed");
                completedTasks++;
                currentTask = nullptr;
            } else if (algorithm == SchedulingAlgorithm::ROUND_ROBIN) {
                // Time quantum expired, preempt
                auto temp = currentTask;
                currentTask = nullptr;
                addToReadyQueue(temp);
            }
        } else {
            // CPU idle
            totalIdleTime++;
            currentTime++;
        }
        
        // Simulate time delay (optional, for visualization)
        std::this_thread::sleep_for(std::chrono::milliseconds(10));
    }
    
    logEvent("=== All tasks completed ===");
    running = false;
}

void Scheduler::displayStatistics() {
    std::cout << "\n========================================" << std::endl;
    std::cout << "SCHEDULING STATISTICS" << std::endl;
    std::cout << "Algorithm: " << getAlgorithmName() << std::endl;
    std::cout << "========================================" << std::endl;
    
    double totalWaitingTime = 0;
    double totalTurnaroundTime = 0;
    
    std::cout << std::left << std::setw(8) << "Task ID" 
              << std::setw(10) << "Priority"
              << std::setw(12) << "Burst Time"
              << std::setw(12) << "Waiting"
              << std::setw(12) << "Turnaround" << std::endl;
    std::cout << std::string(54, '-') << std::endl;
    
    for (const auto& task : allTasks) {
        std::cout << std::left << std::setw(8) << task->getTaskId()
                  << std::setw(10) << task->getPriority()
                  << std::setw(12) << task->getBurstTime()
                  << std::setw(12) << task->getWaitingTime()
                  << std::setw(12) << task->getTurnaroundTime() << std::endl;
        
        totalWaitingTime += task->getWaitingTime();
        totalTurnaroundTime += task->getTurnaroundTime();
    }
    
    std::cout << std::string(54, '-') << std::endl;
    std::cout << std::fixed << std::setprecision(2);
    std::cout << "Average Waiting Time: " << totalWaitingTime / allTasks.size() << std::endl;
    std::cout << "Average Turnaround Time: " << totalTurnaroundTime / allTasks.size() << std::endl;
    std::cout << "Total Execution Time: " << currentTime << std::endl;
    std::cout << "Context Switches: " << contextSwitches << std::endl;
    std::cout << "CPU Utilization: " << ((currentTime - totalIdleTime) * 100.0 / currentTime) << "%" << std::endl;
    std::cout << "========================================\n" << std::endl;
}

std::string Scheduler::getAlgorithmName() const {
    switch (algorithm) {
        case SchedulingAlgorithm::ROUND_ROBIN: return "Round Robin";
        case SchedulingAlgorithm::PRIORITY_PREEMPTIVE: return "Priority Scheduling (Preemptive)";
        case SchedulingAlgorithm::FCFS: return "First Come First Serve";
        case SchedulingAlgorithm::SJF_PREEMPTIVE: return "Shortest Job First (Preemptive)";
        default: return "Unknown";
    }
}
