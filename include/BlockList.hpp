#pragma once
#include <fstream>
#include <iostream>
#include <set>
#define MAX_SIZE 128

template <typename T_val, typename T_idx>
struct Data {
    T_val value;
    T_idx index;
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
    void insertData(const Data<T_val, T_idx>& insert_data) {
        if (insert_data > max_elem) {
            max_elem = insert_data;
        }
        elem_cnt++;
    }
    void deleteData(const Data<T_val, T_idx>& delete_data,
                    const Data<T_val, T_idx>& new_max_elem) {
        max_elem = new_max_elem;
        elem_cnt--;
    }
};

template <typename T_val, typename T_idx>
class NodeBody {
    friend class BlockList<T_val, T_idx>;

   protected:
    Data<T_val, T_idx> arr[MAX_SIZE];

   public:
    int lowerBoundInBody(const Data<T_val, T_idx>& data, int body_size) {
        int answer = -1;
        int l = 0, r = body_size - 1;
        while (l <= r) {
            int mid = l + (r - l) / 2;
            if (arr[mid] >= data) {
                answer = mid;
                r = mid - 1;
            } else {
                l = mid + 1;
            }
        }
        return answer;
    }

    void insertData(const Data<T_val, T_idx>& data, int body_size) {
        int insert_pos = lowerBoundInBody(data, body_size);
        if (insert_pos == -1) {
            insert_pos = body_size;
        }
        for (int i = body_size; i >= insert_pos + 1; --i) {
            arr[i] = arr[i - 1];
        }
        arr[insert_pos] = data;
    }

    bool deleteData(const Data<T_val, T_idx>& data, int body_size,
                    Data<T_val, T_idx>& new_max_elem) {
        int delete_idx = lowerBoundInBody(data, body_size);
        if (delete_idx == -1) {
            return false;
        }
        if (arr[delete_idx] != data) {
            return false;
        }

        for (int i = delete_idx; i < body_size - 1; ++i) {
            arr[i] = arr[i + 1];
        }

        if (!(data != new_max_elem)) {
            Data<T_val, T_idx> new_max(-2, "");  // TODO
            for (int i = 0; i < body_size - 1; ++i) {
                if (arr[i] > new_max) {
                    new_max = arr[i];
                }
            }
            new_max_elem = new_max;
        }
        return true;
    }

    bool findIndex(T_idx index, int body_size) {
        std::set<int> answer;
        int find = -1;
        int l = 0, r = body_size - 1;
        while (l <= r) {
            int mid = l + (r - l) / 2;
            if (arr[mid].index == index) {
                find = mid;
                break;
            } else if (arr[mid].index < index) {
                l = mid + 1;
            } else {
                r = mid - 1;
            }
        }
        if (find == -1) {
            return false;
        }
        answer.insert(find);
        for (int i = find - 1; i >= 0; --i) {
            if (arr[i].index == index) {
                answer.insert(i);
            } else {
                break;
            }
        }
        for (int i = find + 1; i <= body_size - 1; ++i) {
            if (arr[i].index == index) {
                answer.insert(i);
            } else {
                break;
            }
        }
        for (auto it = answer.begin(); it != answer.end(); ++it) {
            // TODO: 输出
        }
        return true;
    }
};

template <typename T_val, typename T_idx>
class BlockList {
   private:
    std::fstream head_file;
    std::fstream body_file;
    std::string head_file_name;
    std::string body_file_name;

   public:
    int findDataInsertHeadPos(const Data<T_val, T_idx>& insert_data) {
        head_file.seekg(0, std::fstream::beg);
        NodeHead<T_val, T_idx> cur_node_head;
        head_file.read(reinterpret_cast<char*>(&cur_node_head),
                       sizeof(NodeHead<T_val, T_idx>));
        int cur_head_g_pos = 0;
        while (cur_node_head.next_head_pos != -1 &&
               insert_data > cur_node_head.max_elem) {
            head_file.seekg(cur_node_head.next_head_pos, std::fstream::beg);
            cur_head_g_pos = head_file.tellg();
            head_file.read(reinterpret_cast<char*>(&cur_node_head),
                           sizeof(NodeHead<T_val, T_idx>));
        }
        if (cur_node_head.elem_cnt >= MAX_SIZE) {
            divide(cur_head_g_pos);
        }

        head_file.seekg(cur_head_g_pos, std::fstream::beg);
        head_file.read(reinterpret_cast<char*>(&cur_node_head),
                       sizeof(NodeHead<T_val, T_idx>));
        if (insert_data > cur_node_head.max_elem) {
            return cur_node_head.next_head_pos;
        }
        return cur_head_g_pos;
    }

    int findDataDeleteHeadPos(const Data<T_val, T_idx>& delete_data) {
        head_file.seekg(0, std::fstream::beg);
        NodeHead<T_val, T_idx> cur_node_head;
        head_file.read(reinterpret_cast<char*>(&cur_node_head),
                       sizeof(NodeHead<T_val, T_idx>));
        int cur_head_g_pos = 0;
        while (delete_data > cur_node_head.max_elem) {
            head_file.seekg(cur_node_head.next_head_pos, std::fstream::beg);
            cur_head_g_pos = head_file.tellg();
            head_file.read(reinterpret_cast<char*>(&cur_node_head),
                           sizeof(NodeHead<T_val, T_idx>));
        }
        return cur_head_g_pos;
    }

   public:
    BlockList() {}
    BlockList(const std::string& head_file_name,
              const std::string& body_file_name) {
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

    void insertHead(const NodeHead<T_val, T_idx>& new_head) {
        head_file.seekp(0, std::fstream::end);
        head_file.write(reinterpret_cast<const char*>(&new_head),
                        sizeof(NodeHead<T_val, T_idx>));
    }

    void insertBody(const NodeBody<T_val, T_idx>& new_body) {
        body_file.seekp(0, std::fstream::end);
        body_file.write(reinterpret_cast<const char*>(&new_body),
                        sizeof(NodeBody<T_val, T_idx>));
    }

    void insertData(const Data<T_val, T_idx>& insert_data) {
        head_file.seekg(0, std::fstream::end);
        if (head_file.tellg() == 0) {
            NodeBody<T_val, T_idx> new_body;
            new_body.arr[0] = insert_data;
            insertBody(new_body);
            NodeHead<T_val, T_idx> new_head;
            // new_head.max_elem = Data<T_val, T_idx>(-1, "");  // TODO
            new_head.elem_cnt = 1;
            new_head.next_head_pos = -1;  // for the last head
            new_head.block_pos = 0;
            insertHead(new_head);
            return;
        }

        int insert_head_pos = findDataInsertHeadPos(insert_data);
        head_file.seekg(insert_head_pos);
        NodeHead<T_val, T_idx> cur_node_head;
        head_file.read(reinterpret_cast<char*>(&cur_node_head),
                       sizeof(NodeHead<T_val, T_idx>));
        cur_node_head.insertData(insert_data);

        head_file.seekp(insert_head_pos);
        head_file.write(reinterpret_cast<char*>(&cur_node_head),
                        sizeof(NodeHead<T_val, T_idx>));

        body_file.seekg(cur_node_head.block_pos);
        NodeBody<T_val, T_idx> cur_block;
        body_file.read(reinterpret_cast<char*>(&cur_block),
                       sizeof(NodeBody<T_val, T_idx>));
        cur_block.insertData(insert_data, cur_node_head.elem_cnt - 1);
        body_file.seekp(cur_node_head.block_pos);
        body_file.write(reinterpret_cast<char*>(&cur_block),
                        sizeof(NodeBody<T_val, T_idx>));
    }

    void divide(int cur_head_g_pos) {
        head_file.seekg(cur_head_g_pos, std::fstream::beg);
        NodeHead<T_val, T_idx> cur_head;
        head_file.read(reinterpret_cast<char*>(&cur_head),
                       sizeof(NodeHead<T_val, T_idx>));
        int cur_body_pos = cur_head.block_pos;

        body_file.seekg(cur_body_pos, std::fstream::beg);
        NodeBody<T_val, T_idx> cur_body;
        body_file.read(reinterpret_cast<char*>(&cur_body),
                       sizeof(NodeBody<T_val, T_idx>));

        int first_size = cur_head.elem_cnt / 2;
        int second_size = cur_head.elem_cnt - first_size;
        NodeBody<T_val, T_idx> first_body, second_body;
        Data first_body_max_elem = cur_body.arr[0];
        Data second_body_max_elem = cur_body.arr[first_size];
        for (int i = 0; i < first_size; ++i) {
            if (cur_body.arr[i] > first_body_max_elem) {
                first_body_max_elem = cur_body.arr[i];
            }
            first_body.arr[i] = cur_body.arr[i];
        }
        for (int i = first_size; i < cur_head.elem_cnt; ++i) {
            if (cur_body.arr[i] > second_body_max_elem) {
                second_body_max_elem = cur_body.arr[i];
            }
            second_body.arr[i - first_size] = cur_body.arr[i];
        }
        insertBody(second_body);
        body_file.seekp(cur_body_pos, std::fstream::beg);
        body_file.write(reinterpret_cast<char*>(&first_body),
                        sizeof(NodeBody<T_val, T_idx>));

        NodeHead<T_val, T_idx> first_head, second_head;
        first_head.elem_cnt = first_size;
        first_head.block_pos = cur_body_pos;
        head_file.seekg(0, std::fstream::end);
        first_head.next_head_pos = head_file.tellg();
        first_head.max_elem = first_body_max_elem;
        second_head.max_elem = second_body_max_elem;
        second_head.elem_cnt = second_size;
        second_head.next_head_pos = cur_head.next_head_pos;
        if (second_head.next_head_pos == -1) {
            second_head.max_elem = Data<T_val, T_idx>(-1, "");  // TODO
        }
        body_file.seekg(0, std::fstream::end);
        second_head.block_pos =
            int(body_file.tellg()) - sizeof(NodeBody<T_val, T_idx>);
        insertHead(second_head);

        head_file.seekp(cur_head_g_pos, std::fstream::beg);
        head_file.write(reinterpret_cast<char*>(&first_head),
                        sizeof(NodeHead<T_val, T_idx>));
    }

    void merge(int cur_head_pos) {
        NodeHead<T_val, T_idx> cur_head;
        head_file.seekg(cur_head_pos);
        head_file.read(reinterpret_cast<char*>(&cur_head),
                       sizeof(NodeHead<T_val, T_idx>));

        NodeHead<T_val, T_idx> next_head;
        head_file.seekg(cur_head.next_head_pos);
        head_file.read(reinterpret_cast<char*>(&next_head),
                       sizeof(NodeHead<T_val, T_idx>));

        NodeBody<T_val, T_idx> cur_body;
        body_file.seekg(cur_head.block_pos);
        body_file.read(reinterpret_cast<char*>(&cur_body),
                       sizeof(NodeBody<T_val, T_idx>));

        NodeBody<T_val, T_idx> next_body;
        body_file.seekg(next_head.block_pos);
        body_file.read(reinterpret_cast<char*>(&next_body),
                       sizeof(NodeBody<T_val, T_idx>));

        NodeHead<T_val, T_idx> new_head;
        NodeBody<T_val, T_idx> new_body;

        new_head.elem_cnt = cur_head.elem_cnt + next_head.elem_cnt;
        new_head.max_elem = (cur_head.max_elem > next_head.max_elem)
                                ? cur_head.max_elem
                                : next_head.max_elem;
        new_head.next_head_pos = next_head.next_head_pos;
        new_head.block_pos = cur_head.block_pos;

        for (int idx = 0; idx < cur_head.elem_cnt; ++idx) {
            new_body.arr[idx] = cur_body.arr[idx];
        }

        for (int idx = 0; idx < next_head.elem_cnt; ++idx) {
            new_body.arr[idx + cur_head.elem_cnt] = next_body.arr[idx];
        }

        head_file.seekp(cur_head_pos);
        head_file.write(reinterpret_cast<char*>(&new_head),
                        sizeof(NodeHead<T_val, T_idx>));
        body_file.seekp(cur_head.block_pos);
        body_file.write(reinterpret_cast<char*>(&new_body),
                        sizeof(NodeBody<T_val, T_idx>));
    }

    void findIndex(std::string index) {
        bool find_it = false;
        head_file.seekg(0, std::fstream::end);
        if (head_file.tellg() == 0) {
            std::cout << "null\n";
            return;
        }
        int find_head_pos =
            findDataInsertHeadPos(Data<T_val, T_idx>(0, index));  // TODO
        NodeHead<T_val, T_idx> cur_head;
        head_file.seekg(find_head_pos);
        head_file.read(reinterpret_cast<char*>(&cur_head),
                       sizeof(NodeHead<T_val, T_idx>));
        while (true) {
            NodeBody<T_val, T_idx> cur_body;
            body_file.seekg(cur_head.block_pos);
            body_file.read(reinterpret_cast<char*>(&cur_body),
                           sizeof(NodeBody<T_val, T_idx>));
            find_it = (cur_body.findIndex(index, cur_head.elem_cnt)) || find_it;
            if (cur_head.max_elem.value == -1 ||
                cur_head.next_head_pos == -1) {  // TODO
                break;
            }
            if (cur_head.max_elem.index > index) {
                break;
            }
            int next_head_pos = cur_head.next_head_pos;
            head_file.seekg(next_head_pos);
            head_file.read(reinterpret_cast<char*>(&cur_head),
                           sizeof(NodeHead<T_val, T_idx>));
        }
        if (find_it) {
            std::cout << "\n";
        } else {
            std::cout << "null\n";
        }
    }

    void deleteData(const Data<T_val, T_idx>& delete_data) {
        int delete_head_pos = findDataDeleteHeadPos(delete_data);
        NodeHead<T_val, T_idx> cur_head;
        head_file.seekg(delete_head_pos);
        head_file.read(reinterpret_cast<char*>(&cur_head),
                       sizeof(NodeHead<T_val, T_idx>));
        int delete_body_pos = cur_head.block_pos;
        NodeBody<T_val, T_idx> cur_body;
        body_file.seekg(delete_body_pos);
        body_file.read(reinterpret_cast<char*>(&cur_body),
                       sizeof(NodeBody<T_val, T_idx>));

        Data new_max_elem = cur_head.max_elem;
        bool success_delete =
            cur_body.deleteData(delete_data, cur_head.elem_cnt, new_max_elem);

        if (success_delete) {
            cur_head.deleteData(delete_data, new_max_elem);
            head_file.seekp(delete_head_pos);
            head_file.write(reinterpret_cast<char*>(&cur_head),
                            sizeof(NodeHead<T_val, T_idx>));

            body_file.seekp(delete_body_pos);
            body_file.write(reinterpret_cast<char*>(&cur_body),
                            sizeof(NodeBody<T_val, T_idx>));

            if (cur_head.next_head_pos != -1) {
                NodeHead<T_val, T_idx> next_head;
                head_file.seekg(cur_head.next_head_pos);
                head_file.read(reinterpret_cast<char*>(&next_head),
                               sizeof(NodeHead<T_val, T_idx>));
                if (cur_head.elem_cnt + next_head.elem_cnt <= MAX_SIZE) {
                    merge(delete_head_pos);
                }
            }
        }
    }


    ~BlockList() {
        head_file.close();
        body_file.close();
    }
};
