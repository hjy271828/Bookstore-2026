#include "../include/UsersManager.hpp"

void UsersManager::add(User user) {
    std::vector<int> find_in_existing = block_list_.findIndex(user.userID);
    if (!find_in_existing.empty()) {
        return;
    }
    int userNo = file_manager_.append(user);
}