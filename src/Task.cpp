#include "../include/Task.h"

Task::Task(int id, int prio, int arrival, int burst)
    : taskId(id), priority(prio), arrivalTime(arrival), burstTime(burst),
      remainingTime(burst), waitingTime(0), turnaroundTime(0),
      startTime(-1), completionTime(-1), lastRunTime(arrival),
      state(TaskState::READY), hasStarted(false) {}

void Task::execute(int timeUnits) {
    if (remainingTime > 0) {
        int execTime = std::min(timeUnits, remainingTime);
        remainingTime -= execTime;
        
        if (remainingTime == 0) {
            state = TaskState::COMPLETED;
        }
    }
}

void Task::updateWaitingTime(int currentTime) {
    if (state == TaskState::READY && hasStarted) {
        waitingTime += (currentTime - lastRunTime);
    }
    lastRunTime = currentTime;
}

void Task::calculateTurnaroundTime() {
    if (completionTime >= 0) {
        turnaroundTime = completionTime - arrivalTime;
        waitingTime = turnaroundTime - burstTime;
    }
}

std::string Task::getStateString() const {
    switch (state) {
        case TaskState::READY: return "READY";
        case TaskState::RUNNING: return "RUNNING";
        case TaskState::BLOCKED: return "BLOCKED";
        case TaskState::COMPLETED: return "COMPLETED";
        default: return "UNKNOWN";
    }
}
