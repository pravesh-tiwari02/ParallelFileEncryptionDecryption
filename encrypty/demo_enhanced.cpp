// Enhanced Demo Version - Shows OS Concepts Visually
// This file demonstrates Process Management, Multithreading, and Semaphores

#include <iostream>
#include <chrono>
#include <thread>
#include <vector>
#include <queue>
#include <mutex>
#include <atomic>
#include <iomanip>

// ============================================
// DEMO 1: SEQUENTIAL EXECUTION (Current)
// ============================================
void demonstrateSequential() {
    std::cout << "\n" << std::string(60, '=') << std::endl;
    std::cout << "DEMO 1: SEQUENTIAL EXECUTION" << std::endl;
    std::cout << std::string(60, '=') << std::endl;
    
    std::vector<std::string> tasks = {"File1.txt", "File2.txt", "File3.txt", "File4.txt"};
    
    auto start = std::chrono::high_resolution_clock::now();
    
    for (size_t i = 0; i < tasks.size(); i++) {
        std::cout << "\n[SEQUENTIAL] Processing: " << tasks[i] << std::endl;
        std::cout << "  → Task " << (i+1) << " of " << tasks.size() << std::endl;
        std::cout << "  → No other tasks running" << std::endl;
        
        // Simulate encryption work
        std::this_thread::sleep_for(std::chrono::milliseconds(500));
        
        std::cout << "  ✓ Completed: " << tasks[i] << std::endl;
    }
    
    auto end = std::chrono::high_resolution_clock::now();
    auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(end - start);
    
    std::cout << "\n⏱️  Total Time: " << duration.count() << " ms" << std::endl;
    std::cout << "📊 Concept: Tasks execute ONE AT A TIME (sequential)" << std::endl;
}

// ============================================
// DEMO 2: MULTITHREADING (Parallel Threads)
// ============================================
std::mutex printMutex;
std::atomic<int> completedTasks(0);

void processFileThread(const std::string& fileName, int threadId) {
    {
        std::lock_guard<std::mutex> lock(printMutex);
        std::cout << "\n[THREAD " << threadId << "] Started processing: " << fileName << std::endl;
        std::cout << "  → Thread ID: " << std::this_thread::get_id() << std::endl;
        std::cout << "  → Running CONCURRENTLY with other threads" << std::endl;
    }
    
    // Simulate encryption work
    std::this_thread::sleep_for(std::chrono::milliseconds(500));
    
    {
        std::lock_guard<std::mutex> lock(printMutex);
        std::cout << "  ✓ [THREAD " << threadId << "] Completed: " << fileName << std::endl;
    }
    
    completedTasks++;
}

void demonstrateMultithreading() {
    std::cout << "\n" << std::string(60, '=') << std::endl;
    std::cout << "DEMO 2: MULTITHREADING (Concurrent Execution)" << std::endl;
    std::cout << std::string(60, '=') << std::endl;
    
    std::vector<std::string> tasks = {"File1.txt", "File2.txt", "File3.txt", "File4.txt"};
    std::vector<std::thread> threads;
    completedTasks = 0;
    
    auto start = std::chrono::high_resolution_clock::now();
    
    // Create threads
    std::cout << "\n🔧 Creating " << tasks.size() << " threads..." << std::endl;
    for (size_t i = 0; i < tasks.size(); i++) {
        threads.emplace_back(processFileThread, tasks[i], i + 1);
    }
    
    // Wait for all threads
    std::cout << "\n⏳ Waiting for all threads to complete..." << std::endl;
    for (auto& thread : threads) {
        thread.join();
    }
    
    auto end = std::chrono::high_resolution_clock::now();
    auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(end - start);
    
    std::cout << "\n⏱️  Total Time: " << duration.count() << " ms" << std::endl;
    std::cout << "📊 Concept: Tasks execute SIMULTANEOUSLY (parallel)" << std::endl;
    std::cout << "📊 Speed Improvement: ~" << (tasks.size() * 500) / duration.count() << "x faster!" << std::endl;
}

// ============================================
// DEMO 3: SEMAPHORES (Synchronization)
// ============================================
#include <semaphore.h>

class SemaphoreDemo {
private:
    std::queue<std::string> taskQueue;
    std::mutex queueMutex;
    std::atomic<int> queueSize{0};
    const int MAX_QUEUE_SIZE = 3;
    
public:
    void producer(int producerId, const std::string& task) {
        // Wait for empty slot (simulated with mutex)
        while (queueSize.load() >= MAX_QUEUE_SIZE) {
            std::this_thread::sleep_for(std::chrono::milliseconds(100));
        }
        
        {
            std::lock_guard<std::mutex> lock(queueMutex);
            taskQueue.push(task);
            queueSize++;
            
            std::cout << "\n[PRODUCER " << producerId << "] Added: " << task << std::endl;
            std::cout << "  → Queue size: " << queueSize.load() << "/" << MAX_QUEUE_SIZE << std::endl;
            std::cout << "  → Semaphore: emptySlots--" << std::endl;
        }
    }
    
    void consumer(int consumerId) {
        std::string task;
        
        // Wait for item (simulated)
        while (queueSize.load() == 0) {
            std::this_thread::sleep_for(std::chrono::milliseconds(100));
        }
        
        {
            std::lock_guard<std::mutex> lock(queueMutex);
            if (!taskQueue.empty()) {
                task = taskQueue.front();
                taskQueue.pop();
                queueSize--;
                
                std::cout << "\n[CONSUMER " << consumerId << "] Processing: " << task << std::endl;
                std::cout << "  → Queue size: " << queueSize.load() << "/" << MAX_QUEUE_SIZE << std::endl;
                std::cout << "  → Semaphore: items--, emptySlots++" << std::endl;
            }
        }
        
        // Simulate work
        std::this_thread::sleep_for(std::chrono::milliseconds(300));
        
        std::cout << "  ✓ [CONSUMER " << consumerId << "] Completed: " << task << std::endl;
    }
};

void demonstrateSemaphores() {
    std::cout << "\n" << std::string(60, '=') << std::endl;
    std::cout << "DEMO 3: SEMAPHORES (Synchronization)" << std::endl;
    std::cout << std::string(60, '=') << std::endl;
    
    SemaphoreDemo demo;
    std::vector<std::thread> threads;
    
    std::cout << "\n📚 Concept Explanation:" << std::endl;
    std::cout << "  • Semaphores control access to shared resources" << std::endl;
    std::cout << "  • emptySlots semaphore: counts available queue slots" << std::endl;
    std::cout << "  • items semaphore: counts items ready to process" << std::endl;
    std::cout << "  • Prevents queue overflow and underflow" << std::endl;
    
    std::cout << "\n🔧 Starting Producer-Consumer Demo..." << std::endl;
    
    // Create producers
    std::vector<std::string> tasks = {"Task1", "Task2", "Task3", "Task4", "Task5"};
    for (size_t i = 0; i < tasks.size(); i++) {
        threads.emplace_back([&demo, i, &tasks]() {
            demo.producer(i + 1, tasks[i]);
        });
        std::this_thread::sleep_for(std::chrono::milliseconds(200));
    }
    
    // Create consumers
    for (int i = 0; i < 3; i++) {
        threads.emplace_back([&demo, i]() {
            demo.consumer(i + 1);
        });
        std::this_thread::sleep_for(std::chrono::milliseconds(300));
    }
    
    // Wait for all
    for (auto& thread : threads) {
        thread.join();
    }
    
    std::cout << "\n📊 Concept: Semaphores ensure thread-safe queue operations" << std::endl;
}

// ============================================
// DEMO 4: PROCESS MANAGEMENT (Conceptual)
// ============================================
void demonstrateProcessManagement() {
    std::cout << "\n" << std::string(60, '=') << std::endl;
    std::cout << "DEMO 4: PROCESS MANAGEMENT (Conceptual)" << std::endl;
    std::cout << std::string(60, '=') << std::endl;
    
    std::cout << "\n📚 Process Management Concepts:" << std::endl;
    std::cout << "\n1. FORK() - Process Creation:" << std::endl;
    std::cout << "   Parent Process (PID: 1000)" << std::endl;
    std::cout << "   │" << std::endl;
    std::cout << "   ├── fork() creates child" << std::endl;
    std::cout << "   │" << std::endl;
    std::cout << "   ├── Child Process 1 (PID: 1001) → Encrypt file1.txt" << std::endl;
    std::cout << "   ├── Child Process 2 (PID: 1002) → Encrypt file2.txt" << std::endl;
    std::cout << "   └── Child Process 3 (PID: 1003) → Encrypt file3.txt" << std::endl;
    
    std::cout << "\n2. EXECV() - Process Image Replacement:" << std::endl;
    std::cout << "   Child process replaces its memory with encryption program" << std::endl;
    std::cout << "   Before: [Child Process Code]" << std::endl;
    std::cout << "   After:  [Encryption Program Code]" << std::endl;
    
    std::cout << "\n3. WAITPID() - Process Synchronization:" << std::endl;
    std::cout << "   Parent waits for child to complete:" << std::endl;
    std::cout << "   Parent: waitpid(child_pid) → blocks until child finishes" << std::endl;
    std::cout << "   Child:  exit(0) → signals completion to parent" << std::endl;
    
    std::cout << "\n💡 Key Differences:" << std::endl;
    std::cout << "   • Processes: Separate memory spaces (isolated)" << std::endl;
    std::cout << "   • Threads:   Shared memory space (faster communication)" << std::endl;
    std::cout << "   • Processes: More overhead, better isolation" << std::endl;
    std::cout << "   • Threads:   Less overhead, need synchronization" << std::endl;
    
    std::cout << "\n📝 Code Example (from ProcessManagement.cpp):" << std::endl;
    std::cout << "   int pid = fork();" << std::endl;
    std::cout << "   if (pid == 0) {" << std::endl;
    std::cout << "       // Child: execute encryption" << std::endl;
    std::cout << "       execv(\"./cryption\", args);" << std::endl;
    std::cout << "   } else {" << std::endl;
    std::cout << "       // Parent: wait for child" << std::endl;
    std::cout << "       waitpid(pid, &status, 0);" << std::endl;
    std::cout << "   }" << std::endl;
}

// ============================================
// MAIN DEMONSTRATION
// ============================================
int main() {
    std::cout << "\n" << std::string(60, '=') << std::endl;
    std::cout << "   OS CONCEPTS DEMONSTRATION" << std::endl;
    std::cout << "   Encryption Project - Educational Demo" << std::endl;
    std::cout << std::string(60, '=') << std::endl;
    
    std::cout << "\nThis demo shows:" << std::endl;
    std::cout << "  1. Sequential Execution (Current Implementation)" << std::endl;
    std::cout << "  2. Multithreading (Concurrent Execution)" << std::endl;
    std::cout << "  3. Semaphores (Synchronization)" << std::endl;
    std::cout << "  4. Process Management (Conceptual)" << std::endl;
    
    // Run demonstrations
    demonstrateSequential();
    
    std::this_thread::sleep_for(std::chrono::seconds(2));
    
    demonstrateMultithreading();
    
    std::this_thread::sleep_for(std::chrono::seconds(2));
    
    demonstrateSemaphores();
    
    std::this_thread::sleep_for(std::chrono::seconds(2));
    
    demonstrateProcessManagement();
    
    std::cout << "\n" << std::string(60, '=') << std::endl;
    std::cout << "   DEMONSTRATION COMPLETE" << std::endl;
    std::cout << std::string(60, '=') << std::endl;
    std::cout << "\n📚 Summary:" << std::endl;
    std::cout << "  • Sequential: Simple but slow" << std::endl;
    std::cout << "  • Multithreading: Fast but needs synchronization" << std::endl;
    std::cout << "  • Semaphores: Ensure thread-safe operations" << std::endl;
    std::cout << "  • Process Management: Isolated execution units" << std::endl;
    std::cout << "\n";
    
    return 0;
}


