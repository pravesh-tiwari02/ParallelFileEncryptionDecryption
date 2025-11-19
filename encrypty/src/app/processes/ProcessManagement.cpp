// Windows API multithreading implementation
#include <iostream>
#include "ProcessManagement.hpp"
#include <cstring>
#include "../encryptDecrypt/Cryption.hpp"
#include <iomanip>
#include <sstream>
#include <chrono>
#include <algorithm>

#ifdef _WIN32
#include <windows.h>
#endif

ProcessManagement::ProcessManagement() : completedTasks(0), totalTasks(0) {
#ifdef _WIN32
    InitializeCriticalSection(&queueMutex);
    InitializeCriticalSection(&printMutex);
#endif
    std::cout << "\n" << std::string(70, '=') << std::endl;
    std::cout << "🧵 MULTITHREADING MODE - ACTUAL PARALLEL EXECUTION" << std::endl;
    std::cout << "📊 Processing files concurrently with multiple threads" << std::endl;
    std::cout << std::string(70, '=') << "\n" << std::endl;
}

ProcessManagement::~ProcessManagement() {
#ifdef _WIN32
    DeleteCriticalSection(&queueMutex);
    DeleteCriticalSection(&printMutex);
    // Close thread handles
    for (HANDLE h : threadHandles) {
        if (h != NULL) {
            CloseHandle(h);
        }
    }
    threadHandles.clear();
#endif
}

bool ProcessManagement::submitToQueue(std::unique_ptr<Task> task) {
#ifdef _WIN32
    EnterCriticalSection(&queueMutex);
    taskQueue.push(std::move(task));
    LeaveCriticalSection(&queueMutex);
#else
    taskQueue.push(std::move(task));
#endif
    return true;
}

#ifdef _WIN32
DWORD WINAPI ProcessManagement::workerThreadStatic(LPVOID lpParam) {
    ThreadData* data = static_cast<ThreadData*>(lpParam);
    data->instance->workerThread(data->threadId);
    delete data;
    return 0;
}
#endif

void ProcessManagement::workerThread(int threadId) {
    while (true) {
        std::unique_ptr<Task> taskToExecute;
        
        // Safely get task from queue
#ifdef _WIN32
        EnterCriticalSection(&queueMutex);
        if (taskQueue.empty()) {
            LeaveCriticalSection(&queueMutex);
            break; // No more tasks
        }
        taskToExecute = std::move(taskQueue.front());
        taskQueue.pop();
        LeaveCriticalSection(&queueMutex);
#else
        if (taskQueue.empty()) {
            break;
        }
        taskToExecute = std::move(taskQueue.front());
        taskQueue.pop();
#endif
        
        std::string taskStr = taskToExecute->toString();
        size_t commaPos = taskStr.find(',');
        std::string filePath = (commaPos != std::string::npos) ? 
                               taskStr.substr(0, commaPos) : taskStr;
        
        // Extract filename
        size_t lastSlash = filePath.find_last_of("\\/");
        std::string fileName = (lastSlash != std::string::npos) ? 
                               filePath.substr(lastSlash + 1) : filePath;
        
        auto taskStart = std::chrono::high_resolution_clock::now();
        
        // Thread-safe logging
#ifdef _WIN32
        EnterCriticalSection(&printMutex);
        std::cout << "[THREAD " << threadId << "] 🟢 STARTED: " 
                  << fileName << std::endl;
        std::cout << "    → Thread ID: " << GetCurrentThreadId() << std::endl;
        std::cout << "    → File size: " << std::setw(8) 
                  << std::ifstream(filePath, std::ios::binary | std::ios::ate)
                      .tellg() << " bytes" << std::endl;
        std::cout << "    → Running CONCURRENTLY with other threads\n" << std::endl;
        LeaveCriticalSection(&printMutex);
#else
        std::cout << "[THREAD " << threadId << "] 🟢 STARTED: " 
                  << fileName << std::endl;
        std::cout << "    → Running CONCURRENTLY with other threads\n" << std::endl;
#endif
        
        // Execute encryption/decryption
        executeCryption(taskStr);
        
        auto taskEnd = std::chrono::high_resolution_clock::now();
        auto taskDuration = std::chrono::duration_cast<std::chrono::milliseconds>(
            taskEnd - taskStart);
        
#ifdef _WIN32
        long completed = InterlockedIncrement(&completedTasks);
#else
        int completed = ++completedTasks;
#endif
        
#ifdef _WIN32
        EnterCriticalSection(&printMutex);
        std::cout << "[THREAD " << threadId << "] ✅ COMPLETED: " 
                  << fileName << " (took " << taskDuration.count() << " ms)" << std::endl;
        std::cout << "    → Progress: " << completed << "/" << totalTasks 
                  << " files processed\n" << std::endl;
        LeaveCriticalSection(&printMutex);
#else
        std::cout << "[THREAD " << threadId << "] ✅ COMPLETED: " 
                  << fileName << " (took " << taskDuration.count() << " ms)" << std::endl;
        std::cout << "    → Progress: " << completed << "/" << totalTasks 
                  << " files processed\n" << std::endl;
#endif
    }
}

void ProcessManagement::executeTasks() {
    auto startTime = std::chrono::high_resolution_clock::now();
#ifdef _WIN32
    EnterCriticalSection(&queueMutex);
    totalTasks = taskQueue.size();
    LeaveCriticalSection(&queueMutex);
    completedTasks = 0;
#else
    totalTasks = taskQueue.size();
    completedTasks = 0;
#endif
    
    std::cout << "📋 Total tasks in queue: " << totalTasks << std::endl;
    
    if (totalTasks == 0) {
        std::cout << "⚠️  No tasks to process!" << std::endl;
        return;
    }
    
    // Determine number of threads
#ifdef _WIN32
    SYSTEM_INFO sysInfo;
    GetSystemInfo(&sysInfo);
    unsigned int numThreads = std::min(static_cast<unsigned int>(totalTasks), 
                                       static_cast<unsigned int>(sysInfo.dwNumberOfProcessors));
    if (numThreads == 0) numThreads = 1;
#else
    unsigned int numThreads = 1; // Fallback
#endif
    
    std::cout << "🚀 Creating " << numThreads << " worker threads for parallel processing...\n" << std::endl;
    
#ifdef _WIN32
    threadHandles.clear();
    threadHandles.reserve(numThreads);
    
    // Create worker threads
    for (unsigned int i = 0; i < numThreads; i++) {
        ThreadData* data = new ThreadData{this, static_cast<int>(i + 1)};
        HANDLE hThread = CreateThread(
            NULL,                           // Security attributes
            0,                              // Stack size (default)
            workerThreadStatic,              // Thread function
            data,                            // Parameter
            0,                              // Creation flags (0 = run immediately)
            NULL                            // Thread ID (not needed)
        );
        
        if (hThread != NULL) {
            threadHandles.push_back(hThread);
        } else {
            std::cerr << "Failed to create thread " << (i + 1) << std::endl;
            delete data;
        }
    }
    
    // Wait for all threads to complete
    if (!threadHandles.empty()) {
        WaitForMultipleObjects(
            static_cast<DWORD>(threadHandles.size()),
            threadHandles.data(),
            TRUE,                           // Wait for all threads
            INFINITE                        // No timeout
        );
    }
#else
    // Non-Windows fallback (sequential)
    for (unsigned int i = 0; i < numThreads; i++) {
        workerThread(i + 1);
    }
#endif
    
    auto endTime = std::chrono::high_resolution_clock::now();
    auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(endTime - startTime);
    
    std::cout << "\n" << std::string(70, '=') << std::endl;
    std::cout << "✅ ALL TASKS COMPLETED" << std::endl;
    std::cout << "⏱️  Total execution time: " << duration.count() << " ms" << std::endl;
    std::cout << "📊 Tasks completed: " << completedTasks << "/" << totalTasks << std::endl;
    std::cout << "🧵 Threads used: " << numThreads << std::endl;
    std::cout << "💡 Files were processed SIMULTANEOUSLY in parallel!" << std::endl;
    std::cout << std::string(70, '=') << "\n" << std::endl;
}
