#include "UsersManager.hpp"
#include "Exception.hpp"

std::vector<Session> UsersManager::session_stack_;

void UsersManager::add(const User& user) {
    std::vector<int> find_in_existing = block_list_.findIndex(user.userID);
    if (!find_in_existing.empty()) {
        throw Error("Invalid");
    }
    int userNo = file_manager_.append(user);
    block_list_.insertData({userNo, user.userID});
}

int UsersManager::cur_privilege() {
    if (session_stack_.empty()) {
        return 0;
    }
    return session_stack_[session_stack_.size() - 1].privilege;
}

void UsersManager::login(const FixedString<30>& userID,
                         const std::optional<FixedString<30>>& password) {
    std::vector<int> find_in_existing = block_list_.findIndex(userID);
    if (find_in_existing.empty()) {
        throw Error("Invalid");
    }
    if (find_in_existing.size() > 1) {
        throw Error("Invalid");
    }
    User cur_user = file_manager_.read(find_in_existing[0]);
    if (password.has_value()) {
        if (password == cur_user.password) {
            Session new_session;
            new_session.userID = userID;
            new_session.userNo = find_in_existing[0];
            new_session.privilege = cur_user.privilege;
            session_stack_.push_back(new_session);
        } else {
            throw Error("Invalid");
        }
    } else {
        if (cur_privilege() > cur_user.privilege) {
            Session new_session;
            new_session.userID = userID;
            new_session.userNo = find_in_existing[0];
            new_session.privilege = cur_user.privilege;
            session_stack_.push_back(new_session);
        } else {
            throw Error("Invalid");
        }
    }
}

void UsersManager::logout() { session_stack_.pop_back(); }

void UsersManager::changePassword(
    const FixedString<30>& userID,
    const std::optional<FixedString<30>>& CurrentPassword,
    const FixedString<30>& NewPassword) {
    std::vector<int> find_in_existing = block_list_.findIndex(userID);
    if (find_in_existing.empty()) {
        throw Error("Invalid");
    }
    if (find_in_existing.size() > 1) {
        throw Error("Invalid");
    }
    User cur_user = file_manager_.read(find_in_existing[0]);
    if (CurrentPassword.has_value()) {
        if (CurrentPassword == cur_user.password) {
            cur_user.password = NewPassword;
            file_manager_.write(find_in_existing[0], cur_user);
        } else {
            throw Error("Invalid");
        }
    } else {
        if (cur_privilege() == 7) {
            cur_user.password = NewPassword;
            file_manager_.write(find_in_existing[0], cur_user);
        } else {
            throw Error("Invalid");
        }
    }
}

void UsersManager::remove(const FixedString<30>& userID) {
    std::vector<int> find_in_existing = block_list_.findIndex(userID);
    if (find_in_existing.empty()) {
        throw Error("Invalid");
    }
    if (find_in_existing.size() > 1) {
        throw Error("Invalid");
    }
    if (!session_stack_.empty()) {
        int session_cnt = session_stack_.size();
        for (int i = 0; i < session_cnt; ++i) {
            if (session_stack_[i].userID == userID) {
                throw Error("Invalid");
            }
        }
    }
    block_list_.deleteData({find_in_existing[0], userID});
}

void UsersManager::useradd(const FixedString<30>& userID,
                           const FixedString<30>& password,
                           const FixedString<30>& username, int privilege) {
    add({userID, password, username, privilege});
}

int UsersManager::selectedBookNo() {
    if (session_stack_.empty()) {
        return -1;
    }
    return session_stack_[session_stack_.size() - 1].bookNo;
}

void UsersManager::selectBook(int bookNo) {
    if (session_stack_.empty()) {
        throw Error("Invalid");
    }
    session_stack_[session_stack_.size() - 1].bookNo = bookNo;
}

FixedString<30> UsersManager::curUserID() {
    if (session_stack_.empty()) {
        throw Error("Invalid");
    }
    return session_stack_[session_stack_.size() - 1].userID;
}

bool UsersManager::isGuest() { return session_stack_.empty(); }