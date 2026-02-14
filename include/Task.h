#ifndef TASK_H
#define TASK_H

#include <string>
#include <chrono>

enum class TaskState {
    READY,
    RUNNING,
    BLOCKED,
    COMPLETED
};

class Task {
private:
    int taskId;
    int priority;
    int arrivalTime;
    int burstTime;
    int remainingTime;
    int waitingTime;
    int turnaroundTime;
    int startTime;
    int completionTime;
    int lastRunTime;
    TaskState state;
    bool hasStarted;

public:
    Task(int id, int prio, int arrival, int burst);
    
    // Getters
    int getTaskId() const { return taskId; }
    int getPriority() const { return priority; }
    int getArrivalTime() const { return arrivalTime; }
    int getBurstTime() const { return burstTime; }
    int getRemainingTime() const { return remainingTime; }
    int getWaitingTime() const { return waitingTime; }
    int getTurnaroundTime() const { return turnaroundTime; }
    int getStartTime() const { return startTime; }
    int getCompletionTime() const { return completionTime; }
    TaskState getState() const { return state; }
    bool isStarted() const { return hasStarted; }
    
    // Setters
    void setState(TaskState newState) { state = newState; }
    void setPriority(int prio) { priority = prio; }
    void setStartTime(int time) { startTime = time; hasStarted = true; }
    void setCompletionTime(int time) { completionTime = time; }
    
    // Operations
    void execute(int timeUnits);
    void updateWaitingTime(int currentTime);
    void calculateTurnaroundTime();
    bool isCompleted() const { return remainingTime == 0; }
    
    std::string getStateString() const;
};

#endif
