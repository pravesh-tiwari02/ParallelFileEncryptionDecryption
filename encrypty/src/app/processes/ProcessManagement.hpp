#ifndef PROCESS_MANAGEMENT_HPP
#define PROCESS_MANAGEMENT_HPP

#ifdef _WIN32
#ifndef _WIN32_WINNT
#define _WIN32_WINNT 0x0601
#endif
#include <windows.h>
#endif

#include <queue>
#include <memory>
#include <iostream>
#include <sstream>
#include <fstream>
#include <iomanip>
#include <vector>
#include <algorithm>
#include "Task.hpp"

class ProcessManagement
{
public:
    ProcessManagement();
    ~ProcessManagement();
    bool submitToQueue(std::unique_ptr<Task> task);
    void executeTasks();

private:
    std::queue<std::unique_ptr<Task>> taskQueue;
    
#ifdef _WIN32
    CRITICAL_SECTION queueMutex;
    CRITICAL_SECTION printMutex;
    volatile long completedTasks;
    volatile long totalTasks;
    std::vector<HANDLE> threadHandles;
    
    static DWORD WINAPI workerThreadStatic(LPVOID lpParam);
    void workerThread(int threadId);
    
    struct ThreadData {
        ProcessManagement* instance;
        int threadId;
    };
#else
    // For non-Windows, we'd use std::thread, but this is Windows-only for now
    void workerThread(int threadId);
#endif
};

#endif
