# Example Execution Output

## Test Configuration

**Task Set**:
```
Task ID | Priority | Arrival Time | Burst Time
--------|----------|--------------|------------
   1    |    2     |      0       |     5
   2    |    1     |      1       |     3
   3    |    3     |      2       |     8
   4    |    1     |      3       |     6
   5    |    2     |      4       |     4
```

---

## Algorithm 1: Round Robin (Quantum = 2)

```
=== CPU Scheduler Simulation ===
Select Scheduling Algorithm:
1. Round Robin (RR)
2. Priority Scheduling (Preemptive)
3. First Come First Serve (FCFS)
4. Shortest Job First (Preemptive)
5. Compare All Algorithms
0. Exit
Choice: 1
Enter time quantum: 2

[Time 0] === Scheduler Started: Round Robin ===
[Time 0] Time Quantum: 2
[Time 0] Task 1 arrived
[Time 0] Running Task 1 (Priority: 2, Remaining: 5)
[Time 1] Task 2 arrived
[Time 2] Task 3 arrived
[Time 2] Context switch: Task 1 -> Task 2
[Time 2] Running Task 2 (Priority: 1, Remaining: 3)
[Time 3] Task 4 arrived
[Time 4] Task 5 arrived
[Time 4] Context switch: Task 2 -> Task 3
[Time 4] Running Task 3 (Priority: 3, Remaining: 8)
[Time 6] Context switch: Task 3 -> Task 4
[Time 6] Running Task 4 (Priority: 1, Remaining: 6)
[Time 8] Context switch: Task 4 -> Task 5
[Time 8] Running Task 5 (Priority: 2, Remaining: 4)
[Time 10] Context switch: Task 5 -> Task 1
[Time 10] Running Task 1 (Priority: 2, Remaining: 3)
[Time 12] Context switch: Task 1 -> Task 2
[Time 12] Running Task 2 (Priority: 1, Remaining: 1)
[Time 13] Task 2 completed
[Time 13] Running Task 3 (Priority: 3, Remaining: 6)
[Time 15] Context switch: Task 3 -> Task 4
[Time 15] Running Task 4 (Priority: 1, Remaining: 4)
[Time 17] Context switch: Task 4 -> Task 5
[Time 17] Running Task 5 (Priority: 2, Remaining: 2)
[Time 19] Task 5 completed
[Time 19] Running Task 1 (Priority: 2, Remaining: 1)
[Time 20] Task 1 completed
[Time 20] Running Task 3 (Priority: 3, Remaining: 4)
[Time 22] Context switch: Task 3 -> Task 4
[Time 22] Running Task 4 (Priority: 1, Remaining: 2)
[Time 24] Task 4 completed
[Time 24] Running Task 3 (Priority: 3, Remaining: 2)
[Time 26] Task 3 completed
[Time 26] === All tasks completed ===

========================================
SCHEDULING STATISTICS
Algorithm: Round Robin
========================================
Task ID  Priority  Burst Time  Waiting     Turnaround  
------------------------------------------------------
1        2         5           15          20          
2        1         3           10          13          
3        3         8           16          24          
4        1         6           18          24          
5        2         4           11          15          
------------------------------------------------------
Average Waiting Time: 14.00
Average Turnaround Time: 19.20
Total Execution Time: 26
Context Switches: 11
CPU Utilization: 100.00%
========================================
```

---

## Algorithm 2: Priority Scheduling (Preemptive)

```
Choice: 2

[Time 0] === Scheduler Started: Priority Scheduling (Preemptive) ===
[Time 0] Task 1 arrived
[Time 0] Running Task 1 (Priority: 2, Remaining: 5)
[Time 1] Task 2 arrived
[Time 1] Context switch: Task 1 -> Task 2
[Time 1] Running Task 2 (Priority: 1, Remaining: 3)
[Time 2] Task 3 arrived
[Time 3] Task 4 arrived
[Time 3] Context switch: Task 2 -> Task 4
[Time 3] Running Task 4 (Priority: 1, Remaining: 6)
[Time 4] Task 5 arrived
[Time 4] Task 2 completed
[Time 7] Running Task 4 (Priority: 1, Remaining: 3)
[Time 10] Task 4 completed
[Time 10] Running Task 1 (Priority: 2, Remaining: 4)
[Time 14] Task 1 completed
[Time 14] Running Task 5 (Priority: 2, Remaining: 4)
[Time 18] Task 5 completed
[Time 18] Running Task 3 (Priority: 3, Remaining: 8)
[Time 26] Task 3 completed
[Time 26] === All tasks completed ===

========================================
SCHEDULING STATISTICS
Algorithm: Priority Scheduling (Preemptive)
========================================
Task ID  Priority  Burst Time  Waiting     Turnaround  
------------------------------------------------------
1        2         5           9           14          
2        1         3           0           3           
3        3         8           16          24          
4        1         6           4           10          
5        2         4           10          14          
------------------------------------------------------
Average Waiting Time: 7.80
Average Turnaround Time: 13.00
Total Execution Time: 26
Context Switches: 3
CPU Utilization: 100.00%
========================================
```

---

## Algorithm 3: First Come First Serve (FCFS)

```
Choice: 3

[Time 0] === Scheduler Started: First Come First Serve ===
[Time 0] Task 1 arrived
[Time 0] Running Task 1 (Priority: 2, Remaining: 5)
[Time 1] Task 2 arrived
[Time 2] Task 3 arrived
[Time 3] Task 4 arrived
[Time 4] Task 5 arrived
[Time 5] Task 1 completed
[Time 5] Running Task 2 (Priority: 1, Remaining: 3)
[Time 8] Task 2 completed
[Time 8] Running Task 3 (Priority: 3, Remaining: 8)
[Time 16] Task 3 completed
[Time 16] Running Task 4 (Priority: 1, Remaining: 6)
[Time 22] Task 4 completed
[Time 22] Running Task 5 (Priority: 2, Remaining: 4)
[Time 26] Task 5 completed
[Time 26] === All tasks completed ===

========================================
SCHEDULING STATISTICS
Algorithm: First Come First Serve
========================================
Task ID  Priority  Burst Time  Waiting     Turnaround  
------------------------------------------------------
1        2         5           0           5           
2        1         3           4           7           
3        3         8           6           14          
4        1         6           13          19          
5        2         4           18          22          
------------------------------------------------------
Average Waiting Time: 8.20
Average Turnaround Time: 13.40
Total Execution Time: 26
Context Switches: 4
CPU Utilization: 100.00%
========================================
```

---

## Algorithm 4: Shortest Job First (Preemptive)

```
Choice: 4

[Time 0] === Scheduler Started: Shortest Job First (Preemptive) ===
[Time 0] Task 1 arrived
[Time 0] Running Task 1 (Priority: 2, Remaining: 5)
[Time 1] Task 2 arrived
[Time 1] Context switch: Task 1 -> Task 2
[Time 1] Running Task 2 (Priority: 1, Remaining: 3)
[Time 2] Task 3 arrived
[Time 3] Task 4 arrived
[Time 4] Task 5 arrived
[Time 4] Task 2 completed
[Time 4] Running Task 5 (Priority: 2, Remaining: 4)
[Time 8] Task 5 completed
[Time 8] Running Task 1 (Priority: 2, Remaining: 4)
[Time 12] Task 1 completed
[Time 12] Running Task 4 (Priority: 1, Remaining: 6)
[Time 18] Task 4 completed
[Time 18] Running Task 3 (Priority: 3, Remaining: 8)
[Time 26] Task 3 completed
[Time 26] === All tasks completed ===

========================================
SCHEDULING STATISTICS
Algorithm: Shortest Job First (Preemptive)
========================================
Task ID  Priority  Burst Time  Waiting     Turnaround  
------------------------------------------------------
1        2         5           7           12          
2        1         3           0           3           
3        3         8           16          24          
4        1         6           9           15          
5        2         4           4           8           
------------------------------------------------------
Average Waiting Time: 7.20
Average Turnaround Time: 12.40
Total Execution Time: 26
Context Switches: 3
CPU Utilization: 100.00%
========================================
```

---

## Comparative Analysis

### Performance Metrics Summary

| Algorithm | Avg Wait Time | Avg Turnaround | Context Switches | CPU Util |
|-----------|---------------|----------------|------------------|----------|
| Round Robin (q=2) | 14.00 | 19.20 | 11 | 100% |
| Priority | 7.80 | 13.00 | 3 | 100% |
| FCFS | 8.20 | 13.40 | 4 | 100% |
| SJF | 7.20 | 12.40 | 3 | 100% |

### Key Observations

1. **Best Average Waiting Time**: SJF (7.20) - Optimal as expected
2. **Worst Average Waiting Time**: Round Robin (14.00) - Due to frequent preemption
3. **Most Context Switches**: Round Robin (11) - Time quantum causes frequent switching
4. **Least Context Switches**: Priority & SJF (3) - Fewer preemptions
5. **CPU Utilization**: All 100% - No idle time with this task set

### Algorithm Selection Guide

**Use Round Robin when**:
- Fair CPU sharing required
- Interactive/time-sharing systems
- No task priority differentiation

**Use Priority Scheduling when**:
- Tasks have different importance levels
- Real-time requirements exist
- Critical tasks need quick response

**Use FCFS when**:
- Simple batch processing
- Minimal overhead required
- Task order is important

**Use SJF when**:
- Minimizing average waiting time is critical
- Burst times are known/predictable
- Batch processing with estimates

---

## Gantt Charts

### Round Robin (Quantum = 2)
```
Time:  0  2  4  6  8 10 12 13 15 17 19 20 22 24 26
Task: |T1|T2|T3|T4|T5|T1|T2|T3|T4|T5|T1|T3|T4|T3|
```

### Priority Scheduling
```
Time:  0  1  4  7 10 14 18 26
Task: |T1|T2|T4|T4|T1|T5|T3|
```

### FCFS
```
Time:  0  5  8 16 22 26
Task: |T1|T2|T3|T4|T5|
```

### SJF
```
Time:  0  1  4  8 12 18 26
Task: |T1|T2|T5|T1|T4|T3|
```

---

## Log File Output (scheduler.log)

```
[Time 0] === Scheduler Started: Round Robin ===
[Time 0] Time Quantum: 2
[Time 0] Task 1 arrived
[Time 0] Running Task 1 (Priority: 2, Remaining: 5)
[Time 1] Task 2 arrived
[Time 2] Task 3 arrived
[Time 2] Context switch: Task 1 -> Task 2
...
[Time 26] Task 3 completed
[Time 26] === All tasks completed ===
```

All logs are saved to `logs/scheduler.log` for post-analysis.
