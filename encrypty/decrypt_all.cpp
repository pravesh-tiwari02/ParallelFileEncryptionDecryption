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
    // Default to test directory, but allow override via command line
    std::string directory = "test";
    if (argc > 1) {
        directory = argv[1];
    }

    std::cout << "\n" << std::string(70, '=') << std::endl;
    std::cout << "🔓 SIMULTANEOUS DECRYPTION MODE" << std::endl;
    std::cout << "📁 Directory: " << directory << std::endl;
    std::cout << "🚀 All files will be decrypted in parallel!" << std::endl;
    std::cout << std::string(70, '=') << "\n" << std::endl;

    try {
#ifdef _WIN32
        DWORD dwAttrib = GetFileAttributesA(directory.c_str());
        if (dwAttrib != INVALID_FILE_ATTRIBUTES && (dwAttrib & FILE_ATTRIBUTE_DIRECTORY)) {
            ProcessManagement processManagement;
            std::vector<std::string> files;
            collectFiles(directory, files);
            
            if (files.empty()) {
                std::cout << "⚠️  No files found in directory: " << directory << std::endl;
                return 1;
            }
            
            std::cout << "📋 Found " << files.size() << " file(s) to decrypt:\n" << std::endl;
            for (const auto& file : files) {
                std::cout << "   - " << file << std::endl;
            }
            std::cout << std::endl;
            
            for (const auto& filePath : files) {
                IO io(filePath);
                std::fstream f_stream = std::move(io.getFileStream());
                
                if (f_stream.is_open()) {
                    auto task = std::make_unique<Task>(std::move(f_stream), Action::DECRYPT, filePath);
                    processManagement.submitToQueue(std::move(task));
                } else {
                    std::cout << "⚠️  Unable to open file: " << filePath << std::endl;
                }
            }
            
            processManagement.executeTasks();
        } else {
            std::cout << "❌ Invalid directory path: " << directory << std::endl;
            return 1;
        }
#else
        if (fs::exists(directory) && fs::is_directory(directory)) {
            ProcessManagement processManagement;
            std::vector<std::string> files;

            for (const auto& entry : fs::recursive_directory_iterator(directory)) {
                if (entry.is_regular_file()) {
                    files.push_back(entry.path().string());
                }
            }
            
            if (files.empty()) {
                std::cout << "⚠️  No files found in directory: " << directory << std::endl;
                return 1;
            }
            
            std::cout << "📋 Found " << files.size() << " file(s) to decrypt:\n" << std::endl;
            for (const auto& file : files) {
                std::cout << "   - " << file << std::endl;
            }
            std::cout << std::endl;

            for (const auto& filePath : files) {
                IO io(filePath);
                std::fstream f_stream = std::move(io.getFileStream());

                if (f_stream.is_open()) {
                    auto task = std::make_unique<Task>(std::move(f_stream), Action::DECRYPT, filePath);
                    processManagement.submitToQueue(std::move(task));
                } else {
                    std::cout << "⚠️  Unable to open file: " << filePath << std::endl;
                }
            }

            processManagement.executeTasks();
        } else {
            std::cout << "❌ Invalid directory path: " << directory << std::endl;
            return 1;
        }
#endif
    } catch (const std::exception& ex) {
        std::cout << "❌ Error: " << ex.what() << std::endl;
        return 1;
    }

    return 0;
}

