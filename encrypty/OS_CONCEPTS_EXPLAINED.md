# Operating System Concepts Used in This Project

## Summary Table

| OS Concept | Current Branch | Multithreading Branch | Purpose |
|------------|---------------|----------------------|---------|
| **File System Operations** | ✅ | ✅ | Directory traversal, file discovery |
| **File I/O** | ✅ | ✅ | Reading/writing encrypted files |
| **Process Management** | ⚠️ (Commented) | ⚠️ (Commented) | Creating child processes |
| **Task Queue** | ✅ | ✅ | Managing encryption tasks |
| **Multithreading** | ❌ | ✅ | Concurrent task execution |
| **Shared Memory** | ❌ | ✅ | IPC between threads |
| **Semaphores** | ❌ | ✅ | Synchronization |
| **Mutexes** | ❌ | ✅ | Critical section protection |
| **Atomic Operations** | ❌ | ✅ | Thread-safe counters |

## Detailed Explanations

### 1. File System Operations

**Implementation:**
- **Windows**: Uses Win32 API (`FindFirstFileA`, `FindNextFileA`, `GetFileAttributesA`)
- **Linux/Unix**: Uses C++17 filesystem library

**OS Concepts:**
- **File System Abstraction**: The OS provides a unified interface to access files regardless of storage medium
- **Directory Traversal**: Recursively navigating directory trees
- **Metadata Access**: Reading file attributes (type, size, permissions)

**Code Example:**
```cpp
// Windows implementation
WIN32_FIND_DATAA findData;
HANDLE hFind = FindFirstFileA(searchPath.c_str(), &findData);
```

### 2. File I/O Operations

**Implementation:**
- Opens files in binary mode for byte-level operations
- Uses C++ file streams (`std::fstream`)

**OS Concepts:**
- **File Descriptors**: OS assigns unique identifiers to open files
- **Buffering**: OS buffers I/O operations for efficiency
- **Seek Operations**: Changing file pointer position
- **Resource Management**: Properly closing file handles

**Code Example:**
```cpp
file_stream.open(file_path, std::ios::in | std::ios::out | std::ios::binary);
```

### 3. Process Management (Intended)

**Implementation:**
- Currently commented out but shows the intended design
- Uses Unix `fork()`, `execv()`, `waitpid()`

**OS Concepts:**
- **Process Creation**: `fork()` creates a copy of the current process
- **Process Image Replacement**: `execv()` replaces process memory with new program
- **Process Synchronization**: `waitpid()` allows parent to wait for child completion
- **Process Hierarchy**: Parent-child relationship between processes

**Code Example:**
```cpp
int childProcessToRun = fork();
if (childProcessToRun == 0) {
    // Child process executes new program
    execv("./cryption", args);
} else {
    // Parent waits for child
    waitpid(childProcessToRun, &status, 0);
}
```

### 4. Task Queue Management

**Implementation:**
- Uses `std::queue` to manage tasks
- Producer-consumer pattern

**OS Concepts:**
- **Inter-Process Communication (IPC)**: Foundation for process/thread communication
- **Task Scheduling**: Queuing mechanism for task execution
- **Resource Management**: Managing limited resources (tasks)

### 5. Multithreading (Multithreading Branch)

**Implementation:**
- Uses C++11 `std::thread`
- Creates detached threads for concurrent execution

**OS Concepts:**
- **Thread Creation**: Creating lightweight execution units
- **Thread Lifecycle**: Thread states (new, running, blocked, terminated)
- **Concurrency**: Multiple threads executing simultaneously
- **Thread Synchronization**: Coordinating thread execution

### 6. Shared Memory (Multithreading Branch)

**Implementation:**
- Uses POSIX shared memory (`shm_open`, `mmap`)
- Creates shared memory segments accessible by multiple threads

**OS Concepts:**
- **Memory Mapping**: Mapping files/segments into process address space
- **Inter-Process Communication**: Sharing data between processes/threads
- **Memory Protection**: Setting read/write permissions
- **Virtual Memory**: OS virtual memory management

**Code Example:**
```cpp
shmFd = shm_open(SHM_NAME, O_CREAT | O_RDWR, 0666);
sharedMem = mmap(nullptr, sizeof(SharedMemory), PROT_READ | PROT_WRITE, 
                 MAP_SHARED, shmFd, 0);
```

### 7. Semaphores (Multithreading Branch)

**Implementation:**
- Named POSIX semaphores
- Two semaphores: `itemsSemaphore` and `emptySlotsSemaphore`

**OS Concepts:**
- **Synchronization Primitive**: Controlling access to shared resources
- **Producer-Consumer Problem**: Classic synchronization problem
- **Blocking Operations**: Threads block when semaphore count is zero
- **Atomic Operations**: Semaphore operations are atomic

**Code Example:**
```cpp
sem_wait(emptySlotsSemaphore);  // Wait for available slot
// ... critical section ...
sem_post(itemsSemaphore);       // Signal new item available
```

### 8. Mutexes (Multithreading Branch)

**Implementation:**
- C++11 `std::mutex` with `std::unique_lock`

**OS Concepts:**
- **Mutual Exclusion**: Only one thread can hold the lock
- **Critical Section**: Protected code region
- **Deadlock Prevention**: Proper lock ordering
- **RAII Pattern**: Automatic lock management

**Code Example:**
```cpp
std::unique_lock<std::mutex> lock(queueLock);
// Critical section protected
```

### 9. Atomic Operations (Multithreading Branch)

**Implementation:**
- C++11 `std::atomic` for thread-safe counters

**OS Concepts:**
- **Atomicity**: Operations complete entirely or not at all
- **Memory Ordering**: Guarantees about memory visibility
- **Lock-Free Programming**: Avoiding mutexes for simple operations
- **Race Condition Prevention**: Ensuring data consistency

**Code Example:**
```cpp
std::atomic<int> size;
size.fetch_add(1);  // Atomic increment
```

## OS Concepts Flow Diagram

```
┌─────────────────────────────────────────┐
│         Application Layer               │
│  (main.cpp, ProcessManagement)         │
└──────────────┬──────────────────────────┘
               │
               ▼
┌─────────────────────────────────────────┐
│      OS Abstraction Layer               │
│  (File I/O, Process, Thread APIs)      │
└──────────────┬──────────────────────────┘
               │
               ▼
┌─────────────────────────────────────────┐
│      Operating System Kernel            │
│  - Process Scheduler                   │
│  - Memory Manager                      │
│  - File System                         │
│  - Interrupt Handler                   │
└─────────────────────────────────────────┘
```

## Real-World OS Concepts Demonstrated

1. **Process Scheduling**: Task queue mimics OS process scheduler
2. **Memory Management**: Shared memory demonstrates virtual memory concepts
3. **Synchronization**: Semaphores and mutexes show OS synchronization mechanisms
4. **I/O Management**: File operations demonstrate OS I/O subsystem
5. **IPC Mechanisms**: Shared memory and semaphores show inter-process communication

## Learning Outcomes

This project demonstrates:
- How applications interact with the OS kernel
- Process and thread lifecycle management
- Synchronization primitives and their use cases
- File system operations and I/O management
- Inter-process communication mechanisms
- Platform abstraction and portability


