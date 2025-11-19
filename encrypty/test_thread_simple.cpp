#define _WIN32_WINNT 0x0601
#include <thread>
#include <iostream>
#include <mutex>

std::mutex m;

int main() {
    std::cout << "Threading test" << std::endl;
    return 0;
}

