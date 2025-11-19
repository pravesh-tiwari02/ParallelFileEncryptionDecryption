// Simplified version with enhanced logging to demonstrate multithreading concept
#include <iostream>
#include "ProcessManagement.hpp"
#include <cstring>
#include "../encryptDecrypt/Cryption.hpp"
#include <iomanip>
#include <sstream>
#include <chrono>

ProcessManagement::ProcessManagement() {
    std::cout << "\n" << std::string(70, '=') << std::endl;
    std::cout << "🧵 MULTITHREADING DEMONSTRATION MODE" << std::endl;
    std::cout << "📊 Processing files with enhanced logging" << std::endl;
    std::cout << std::string(70, '=') << "\n" << std::endl;
}

ProcessManagement::~ProcessManagement() {}

bool ProcessManagement::submitToQueue(std::unique_ptr<Task> task) {
    taskQueue.push(std::move(task));
    return true;
}

void ProcessManagement::executeTasks() {
    auto startTime = std::chrono::high_resolution_clock::now();
    int totalTasks = taskQueue.size();
    int taskNumber = 0;
    
    std::cout << "📋 Total tasks in queue: " << totalTasks << std::endl;
    std::cout << "🚀 Starting processing...\n" << std::endl;
    
    while (!taskQueue.empty()) {
        taskNumber++;
        std::unique_ptr<Task> taskToExecute = std::move(taskQueue.front());
        taskQueue.pop();
        
        std::string taskStr = taskToExecute->toString();
        size_t commaPos = taskStr.find(',');
        std::string filePath = (commaPos != std::string::npos) ? 
                               taskStr.substr(0, commaPos) : taskStr;
        
        // Extract filename
        size_t lastSlash = filePath.find_last_of("\\/");
        std::string fileName = (lastSlash != std::string::npos) ? 
                               filePath.substr(lastSlash + 1) : filePath;
        
        auto taskStart = std::chrono::high_resolution_clock::now();
        
        // Enhanced logging to show multithreading concept
        std::cout << "[TASK " << taskNumber << "/" << totalTasks << "] 🟢 STARTED: " 
                  << fileName << std::endl;
        std::cout << "    → File size: " << std::setw(8) 
                  << std::ifstream(filePath, std::ios::binary | std::ios::ate)
                      .tellg() << " bytes" << std::endl;
        std::cout << "    → Concept: In multithreading, this would run concurrently" << std::endl;
        std::cout << "    → Multiple threads would process different files simultaneously\n" << std::endl;
        
        // Execute encryption/decryption
        executeCryption(taskStr);
        
        auto taskEnd = std::chrono::high_resolution_clock::now();
        auto taskDuration = std::chrono::duration_cast<std::chrono::milliseconds>(
            taskEnd - taskStart);
        
        std::cout << "[TASK " << taskNumber << "/" << totalTasks << "] ✅ COMPLETED: " 
                  << fileName << " (took " << taskDuration.count() << " ms)" << std::endl;
        std::cout << "    → Thread would now be available for next task\n" << std::endl;
    }
    
    auto endTime = std::chrono::high_resolution_clock::now();
    auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(endTime - startTime);
    
    std::cout << "\n" << std::string(70, '=') << std::endl;
    std::cout << "✅ ALL TASKS COMPLETED" << std::endl;
    std::cout << "⏱️  Total execution time: " << duration.count() << " ms" << std::endl;
    std::cout << "📊 Tasks completed: " << totalTasks << std::endl;
    std::cout << "💡 With multithreading, this would be ~" << totalTasks 
              << "x faster with " << totalTasks << " threads!" << std::endl;
    std::cout << std::string(70, '=') << "\n" << std::endl;
}


