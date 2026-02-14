#ifndef SCHEDULER_H
#define SCHEDULER_H

#include "Task.h"
#include <vector>
#include <queue>
#include <memory>
#include <mutex>
#include <condition_variable>
#include <thread>
#include <fstream>

enum class SchedulingAlgorithm {
    ROUND_ROBIN,
    PRIORITY_PREEMPTIVE,
    FCFS,
    SJF_PREEMPTIVE
};

struct TaskComparator {
    bool operator()(const std::shared_ptr<Task>& t1, const std::shared_ptr<Task>& t2) {
        return t1->getPriority() > t2->getPriority(); // Lower priority value = higher priority
    }
};

struct SJFComparator {
    bool operator()(const std::shared_ptr<Task>& t1, const std::shared_ptr<Task>& t2) {
        return t1->getRemainingTime() > t2->getRemainingTime();
    }
};

class Scheduler {
private:
    std::vector<std::shared_ptr<Task>> allTasks;
    std::queue<std::shared_ptr<Task>> readyQueue;
    std::priority_queue<std::shared_ptr<Task>, std::vector<std::shared_ptr<Task>>, TaskComparator> priorityQueue;
    std::priority_queue<std::shared_ptr<Task>, std::vector<std::shared_ptr<Task>>, SJFComparator> sjfQueue;
    
    std::shared_ptr<Task> currentTask;
    SchedulingAlgorithm algorithm;
    int timeQuantum;
    int currentTime;
    int totalIdleTime;
    int contextSwitches;
    bool running;
    
    std::mutex schedulerMutex;
    std::condition_variable cv;
    std::ofstream logFile;
    
    void addToReadyQueue(std::shared_ptr<Task> task);
    std::shared_ptr<Task> getNextTask();
    void contextSwitch(std::shared_ptr<Task> nextTask);
    void checkArrivals();
    void logEvent(const std::string& event);
    
public:
    Scheduler(SchedulingAlgorithm algo, int quantum = 2);
    ~Scheduler();
    
    void addTask(int id, int priority, int arrival, int burst);
    void run();
    void displayStatistics();
    
    std::string getAlgorithmName() const;
};

#endif
