#include "IO.hpp"
#include <iostream>
#include <string>
#include <fstream>
#include <sstream>

class ReadEnv{
    public:
        std::string getenv(){
            std::string env_path = ".env";
            IO io(env_path);
            std::fstream f_stream = io.getFileStream();
            std::stringstream buffer;
            buffer << f_stream.rdbuf();
            std::string content = buffer.str();
            // Remove UTF-8 BOM if present (EF BB BF)
            if (content.length() >= 3) {
                unsigned char b0 = static_cast<unsigned char>(content[0]);
                unsigned char b1 = static_cast<unsigned char>(content[1]);
                unsigned char b2 = static_cast<unsigned char>(content[2]);
                if (b0 == 0xEF && b1 == 0xBB && b2 == 0xBF) {
                    content.erase(0, 3);
                }
            }
            // Remove any non-printable characters from the start
            while (!content.empty() && (static_cast<unsigned char>(content[0]) < 32 || static_cast<unsigned char>(content[0]) > 126)) {
                content.erase(0, 1);
            }
            // Trim whitespace and newlines from end
            while (!content.empty() && (content.back() == ' ' || content.back() == '\t' || content.back() == '\n' || content.back() == '\r')) {
                content.pop_back();
            }
            return content;
        }    
};