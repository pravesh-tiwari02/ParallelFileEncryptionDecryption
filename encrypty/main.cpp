#include <iostream>
#include <string>
#include <vector>
#ifdef _WIN32
    #include <windows.h>
    #include <io.h>
#else
    #include <filesystem>
    namespace fs = std::filesystem;
#endif
#include "./src/app/processes/ProcessManagement.hpp"
#include "./src/app/processes/Task.hpp"
#include "./src/app/fileHandling/IO.hpp"

#ifdef _WIN32
void collectFiles(const std::string& directory, std::vector<std::string>& files) {
    std::string searchPath = directory + "\\*";
    WIN32_FIND_DATAA findData;
    HANDLE hFind = FindFirstFileA(searchPath.c_str(), &findData);
    
    if (hFind == INVALID_HANDLE_VALUE) {
        return;
    }
    
    do {
        if (findData.cFileName[0] == '.') {
            continue;
        }
        
        std::string fullPath = directory + "\\" + findData.cFileName;
        
        if (findData.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) {
            collectFiles(fullPath, files);
        } else {
            files.push_back(fullPath);
        }
    } while (FindNextFileA(hFind, &findData));
    
    FindClose(hFind);
}
#endif

int main(int argc, char* argv[]) {
    std::string directory;
    std::string action;

    std::cout << "Enter the directory path: ";
    std::getline(std::cin, directory);

    std::cout << "Enter the action (encrypt/decrypt): ";
    std::getline(std::cin, action);

    try {
#ifdef _WIN32
        DWORD dwAttrib = GetFileAttributesA(directory.c_str());
        if (dwAttrib != INVALID_FILE_ATTRIBUTES && (dwAttrib & FILE_ATTRIBUTE_DIRECTORY)) {
            ProcessManagement processManagement;
            std::vector<std::string> files;
            collectFiles(directory, files);
            
            for (const auto& filePath : files) {
                IO io(filePath);
                std::fstream f_stream = std::move(io.getFileStream());
                
                if (f_stream.is_open()) {
                    Action taskAction = (action == "encrypt") ? Action::ENCRYPT : Action::DECRYPT;
                    auto task = std::make_unique<Task>(std::move(f_stream), taskAction, filePath);
                    processManagement.submitToQueue(std::move(task));
                } else {
                    std::cout << "Unable to open file: " << filePath << std::endl;
                }
            }
            
            processManagement.executeTasks();
        } else {
            std::cout << "Invalid directory path!" << std::endl;
        }
#else
        if (fs::exists(directory) && fs::is_directory(directory)) {
            ProcessManagement processManagement;

            for (const auto& entry : fs::recursive_directory_iterator(directory)) {
                if (entry.is_regular_file()) {
                    std::string filePath = entry.path().string();
                    IO io(filePath);
                    std::fstream f_stream = std::move(io.getFileStream());

                    if (f_stream.is_open()) {
                        Action taskAction = (action == "encrypt") ? Action::ENCRYPT : Action::DECRYPT;
                        auto task = std::make_unique<Task>(std::move(f_stream), taskAction, filePath);
                        processManagement.submitToQueue(std::move(task));
                    } else {
                        std::cout << "Unable to open file: " << filePath << std::endl;
                    }
                }
            }

            processManagement.executeTasks();
        } else {
            std::cout << "Invalid directory path!" << std::endl;
        }
#endif
    } catch (const std::exception& ex) {
        std::cout << "Error: " << ex.what() << std::endl;
    }

    return 0;
}