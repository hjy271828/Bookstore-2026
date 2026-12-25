#include "FileManager.hpp"
#include "Type.hpp"
#include "Exception.hpp"

template <typename T>
T FileManager<T>::read(int number) {
    if (number < 0 || number > size() - 1) {
        throw Error("Invalid");
    }
    T read_content;
    file.seekg(number * sizeof(T));
    file.read(reinterpret_cast<char*>(&read_content), sizeof(T));
    return read_content;
}

template <typename T>
void FileManager<T>::write(int number, const T& new_content) {
    if (number < 0 || number > size() - 1) {
        throw Error("Invalid");
    }
    file.seekp(number * sizeof(T));
    file.write(reinterpret_cast<const char*>(&new_content), sizeof(T));
}

template <typename T>
int FileManager<T>::append(const T& new_content) {
    file.seekp(0, std::fstream::end);
    file.write(reinterpret_cast<const char*>(&new_content), sizeof(T));
    return size() - 1;
}

template <typename T>
int FileManager<T>::size() {
    file.seekg(0, std::fstream::end);
    int pos = file.tellg();
    return pos / sizeof(T);
}

template <typename T>
bool FileManager<T>::empty() {
    return size() == 0;
}

template class FileManager<User>;
template class FileManager<Book>;
template class FileManager<Transaction>;
template class FileManager<Operation>;