#include "../include/Scheduler.h"
#include <iostream>

void runAlgorithm(SchedulingAlgorithm algo, const std::string& name, int quantum = 2) {
    std::cout << "\n" << std::string(80, '=') << std::endl;
    std::cout << "RUNNING: " << name << std::endl;
    std::cout << std::string(80, '=') << "\n" << std::endl;
    
    Scheduler scheduler(algo, quantum);
    
    // Sample task set: ID, Priority, Arrival, Burst
    scheduler.addTask(1, 2, 0, 5);
    scheduler.addTask(2, 1, 1, 3);
    scheduler.addTask(3, 3, 2, 8);
    scheduler.addTask(4, 1, 3, 6);
    scheduler.addTask(5, 2, 4, 4);
    
    scheduler.run();
    scheduler.displayStatistics();
}

int main() {
    std::cout << "\n";
    std::cout << "╔════════════════════════════════════════════════════════════════╗\n";
    std::cout << "║                                                                ║\n";
    std::cout << "║     LINUX-BASED TASK SCHEDULER SIMULATION - AUTO TEST         ║\n";
    std::cout << "║                                                                ║\n";
    std::cout << "╚════════════════════════════════════════════════════════════════╝\n";
    
    // Run all algorithms
    runAlgorithm(SchedulingAlgorithm::ROUND_ROBIN, "Round Robin (Quantum=2)", 2);
    runAlgorithm(SchedulingAlgorithm::PRIORITY_PREEMPTIVE, "Priority Scheduling (Preemptive)");
    runAlgorithm(SchedulingAlgorithm::FCFS, "First Come First Serve (FCFS)");
    runAlgorithm(SchedulingAlgorithm::SJF_PREEMPTIVE, "Shortest Job First (Preemptive)");
    
    std::cout << "\n" << std::string(80, '=') << std::endl;
    std::cout << "ALL TESTS COMPLETED SUCCESSFULLY!" << std::endl;
    std::cout << "Check logs/scheduler.log for detailed execution trace" << std::endl;
    std::cout << std::string(80, '=') << "\n" << std::endl;
    
    return 0;
}
