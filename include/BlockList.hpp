#pragma once
#include <fstream>
#include <iostream>
#include <vector>
#include <filesystem>
#define MAX_SIZE 128

template <typename T_val, typename T_idx>
struct Data {
    T_val value;
    T_idx index;
    bool operator>(const Data& another) const {
        if (index != another.index) {
            return index > another.index;
        }
        return value > another.value;
    }
    bool operator<(const Data& another) const { return another > (*this); }
    bool operator>=(const Data& another) const { return !((*this) < another); }
    bool operator<=(const Data& another) const { return !((*this) > another); }
    bool operator==(const Data& another) const {
        return index == another.index && value == another.value;
    }
    bool operator!=(const Data& another) const { return !((*this) == another); }
};

template <typename T_val, typename T_idx>
class BlockList;

template <typename T_val, typename T_idx>
class NodeHead {
    friend class BlockList<T_val, T_idx>;

   protected:
    int block_pos;
    int next_head_pos;
    Data<T_val, T_idx> max_elem;
    int elem_cnt;

   public:
    void insertData(const Data<T_val, T_idx>& insert_data);
    void deleteData(const Data<T_val, T_idx>& new_max_elem);
};

template <typename T_val, typename T_idx>
class NodeBody {
    friend class BlockList<T_val, T_idx>;

   protected:
    Data<T_val, T_idx> arr[MAX_SIZE];

   public:
    int lowerBoundInBody(const Data<T_val, T_idx>& data, int body_size);

    void insertData(const Data<T_val, T_idx>& data, int body_size);

    bool deleteData(const Data<T_val, T_idx>& data, int body_size,
                    Data<T_val, T_idx>& new_max_elem);

    bool findIndex(const T_idx& index, int body_size,
                   std::vector<T_val>& find_results);

    void findAll(int body_size, std::vector<T_val>& find_results);
};

template <typename T_val, typename T_idx>
class BlockList {
   private:
    std::fstream head_file;
    std::fstream body_file;
    std::string head_file_name;
    std::string body_file_name;

    int findDataInsertHeadPos(const Data<T_val, T_idx>& insert_data);

    int findDataDeleteHeadPos(const Data<T_val, T_idx>& delete_data);

    int findIndexHead(const T_idx& index);

    void insertHead(const NodeHead<T_val, T_idx>& new_head);

    void insertBody(const NodeBody<T_val, T_idx>& new_body);

    void divide(int cur_head_g_pos);

    void merge(int cur_head_pos);

   public:
    BlockList() {}
    BlockList(const std::string& head_file_name,
              const std::string& body_file_name) {
        std::filesystem::path p_head(head_file_name);
        if (p_head.has_parent_path()) {
            std::filesystem::create_directories(p_head.parent_path());
        }
        std::filesystem::path p_body(head_file_name);
        if (p_body.has_parent_path()) {
            std::filesystem::create_directories(p_body.parent_path());
        }
        head_file.open(head_file_name, std::fstream::binary | std::fstream::in |
                                           std::fstream::out);
        if (!head_file.is_open()) {
            std::fstream create_file(head_file_name,
                                     std::fstream::binary | std::fstream::out);
            create_file.close();
            head_file.open(head_file_name, std::fstream::binary |
                                               std::fstream::in |
                                               std::fstream::out);
        }
        body_file.open(body_file_name, std::fstream::binary | std::fstream::in |
                                           std::fstream::out);
        if (!body_file.is_open()) {
            std::fstream create_file(body_file_name,
                                     std::fstream::binary | std::fstream::out);
            create_file.close();
            body_file.open(body_file_name, std::fstream::binary |
                                               std::fstream::in |
                                               std::fstream::out);
        }
    }

    void insertData(const Data<T_val, T_idx>& insert_data);

    std::vector<T_val> findIndex(const T_idx& index);

    std::vector<T_val> findAll();

    void deleteData(const Data<T_val, T_idx>& delete_data);

    ~BlockList() {
        head_file.close();
        body_file.close();
    }
};
