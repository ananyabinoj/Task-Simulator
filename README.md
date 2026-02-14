# Linux-Based Task Scheduler Simulation in C++

## Project Overview

A production-grade CPU scheduler simulation demonstrating real-world operating system scheduling algorithms with proper concurrency control, state management, and performance metrics.

---

## Features Implemented

✅ **Task States**: READY, RUNNING, BLOCKED, COMPLETED  
✅ **Context Switching**: Realistic task preemption and switching  
✅ **Time Slicing**: Configurable quantum for Round Robin  
✅ **Priority-Based Execution**: Preemptive priority scheduling  
✅ **Preemption**: Dynamic task interruption based on algorithm  
✅ **CPU Utilization Tracking**: Idle time and efficiency metrics  
✅ **Concurrency**: Thread-safe operations with mutex/condition variables  
✅ **Multiple Algorithms**: RR, Priority, FCFS, SJF (Preemptive)  
✅ **Statistics**: Waiting time, turnaround time, context switches  
✅ **Log Export**: Detailed execution logs to file  

---



### Prerequisites
- g++ compiler with C++17 support
- Linux/WSL/MinGW environment
- pthread library

### Compilation

**Option 1: Single Command**
```bash
g++ -std=c++17 -pthread -o scheduler src/main.cpp src/Task.cpp src/Scheduler.cpp -I./include
```


### Execution
```bash
./scheduler
```

---

rmware Engineer
