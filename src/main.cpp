#include "../include/Scheduler.h"
#include <iostream>
#include <vector>

void displayMenu() {
    std::cout << "\n=== CPU Scheduler Simulation ===" << std::endl;
    std::cout << "Select Scheduling Algorithm:" << std::endl;
    std::cout << "1. Round Robin (RR)" << std::endl;
    std::cout << "2. Priority Scheduling (Preemptive)" << std::endl;
    std::cout << "3. First Come First Serve (FCFS)" << std::endl;
    std::cout << "4. Shortest Job First (Preemptive)" << std::endl;
    std::cout << "5. Compare All Algorithms" << std::endl;
    std::cout << "0. Exit" << std::endl;
    std::cout << "Choice: ";
}

void runSimulation(SchedulingAlgorithm algo, int quantum = 2) {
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

void compareAlgorithms() {
    std::cout << "\n=== ALGORITHM COMPARISON ===" << std::endl;
    std::cout << "Running same task set on all algorithms...\n" << std::endl;
    
    std::vector<SchedulingAlgorithm> algorithms = {
        SchedulingAlgorithm::ROUND_ROBIN,
        SchedulingAlgorithm::PRIORITY_PREEMPTIVE,
        SchedulingAlgorithm::FCFS,
        SchedulingAlgorithm::SJF_PREEMPTIVE
    };
    
    for (auto algo : algorithms) {
        runSimulation(algo, 2);
        std::cout << "\nPress Enter to continue...";
        std::cin.ignore();
        std::cin.get();
    }
}

int main() {
    int choice;
    int quantum;
    
    while (true) {
        displayMenu();
        std::cin >> choice;
        
        if (choice == 0) {
            std::cout << "Exiting..." << std::endl;
            break;
        }
        
        switch (choice) {
            case 1:
                std::cout << "Enter time quantum: ";
                std::cin >> quantum;
                runSimulation(SchedulingAlgorithm::ROUND_ROBIN, quantum);
                break;
            case 2:
                runSimulation(SchedulingAlgorithm::PRIORITY_PREEMPTIVE);
                break;
            case 3:
                runSimulation(SchedulingAlgorithm::FCFS);
                break;
            case 4:
                runSimulation(SchedulingAlgorithm::SJF_PREEMPTIVE);
                break;
            case 5:
                compareAlgorithms();
                break;
            default:
                std::cout << "Invalid choice!" << std::endl;
        }
        
        std::cout << "\nPress Enter to continue...";
        std::cin.ignore();
        std::cin.get();
    }
    
    return 0;
}
