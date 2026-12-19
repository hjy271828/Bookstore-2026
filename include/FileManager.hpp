#pragma once
#include <fstream>
#include <string>

template <typename T>
class FileManager {
   private:
    std::fstream file;

   public:
    FileManager(std::string file_name) {
        file.open(file_name,
                  std::fstream::binary | std::fstream::in | std::fstream::out);
        if (!file.is_open()) {
            std::fstream create_file(file_name,
                                     std::fstream::binary | std::fstream::out);
            create_file.close();
            file.open(file_name, std::fstream::binary | std::fstream::in |
                                     std::fstream::out);
        }
    };
    T read(int number);
    void write(int number, const T& new_content);
    int append(const T& new_content);
    int size();
    bool empty();
    ~FileManager() { file.close(); }
};