#include "../include/UsersManager.hpp"

void UsersManager::add(User user) {
    std::vector<int> find_in_existing = block_list_.findIndex(user.userID);
    if (!find_in_existing.empty()) {
        return;
    }
    int userNo = file_manager_.append(user);
    block_list_.insertData({userNo, user.userID});
}

int UsersManager::cur_privilege() {
    if (!session_stack_.empty()) {
        return 0;
    }
    return session_stack_[session_stack_.size() - 1].privilege;
}

void UsersManager::login(FixedString<32> userID,
                         std::optional<FixedString<32>> password) {
    std::vector<int> find_in_existing = block_list_.findIndex(userID);
    if (find_in_existing.empty()) {
        return;
    }
    if (find_in_existing.size() > 1) {
        return;
    }
    User cur_user = file_manager_.read(find_in_existing[0]);
    if (password.has_value()) {
        if (password == cur_user.password) {
            Session new_session;
            new_session.userID = userID;
            new_session.userNo = find_in_existing[0];
            new_session.privilege = cur_user.privilege;
            session_stack_.push_back(new_session);
        }
    } else {
        if (cur_privilege() > cur_user.privilege) {
            Session new_session;
            new_session.userID = userID;
            new_session.userNo = find_in_existing[0];
            new_session.privilege = cur_user.privilege;
            session_stack_.push_back(new_session);
        }
    }
}

void UsersManager::logout() {
    if (cur_privilege() < 1) {
        return;
    }
    session_stack_.pop_back();
}

void UsersManager::changePassword(
    FixedString<32> userID, std::optional<FixedString<32>> CurrentPassword,
    FixedString<32> NewPassword) {
    if (cur_privilege() < 1) {
        return;
    }
    std::vector<int> find_in_existing = block_list_.findIndex(userID);
    if (find_in_existing.empty()) {
        return;
    }
    if (find_in_existing.size() > 1) {
        return;
    }
    User cur_user = file_manager_.read(find_in_existing[0]);
    if (CurrentPassword.has_value()) {
        if (CurrentPassword == cur_user.password) {
            cur_user.password = NewPassword;
            file_manager_.write(find_in_existing[0], cur_user);
        }
    } else {
        if (cur_privilege() == 7) {
            cur_user.password = NewPassword;
            file_manager_.write(find_in_existing[0], cur_user);
        }
    }
}

void UsersManager::remove(FixedString<32> userID) {
    if (cur_privilege() < 7) {
        return;
    }
    std::vector<int> find_in_existing = block_list_.findIndex(userID);
    if (find_in_existing.empty()) {
        return;
    }
    if (find_in_existing.size() > 1) {
        return;
    }
    if (!session_stack_.empty()) {
        int session_cnt = session_stack_.size();
        for (int i = 0; i < session_cnt; ++i) {
            if (session_stack_[i].userID == userID) {
                return;
            }
        }
    }
    block_list_.deleteData({find_in_existing[0], userID});
}

void UsersManager::useradd(FixedString<32> userID, FixedString<32> password,
                           FixedString<32> username, int privilege) {
    if (cur_privilege() < 3) {
        return;
    }
    add({userID, password, username, privilege});
}
