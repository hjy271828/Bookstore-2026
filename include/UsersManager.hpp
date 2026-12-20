#pragma once
#include <string>
#include "Type.hpp"
#include "FileManager.hpp"
#include "BlockList.hpp"
#include <optional>

class UsersManager {
   private:
    FileManager<User> file_manager_;
    BlockList<int, FixedString<32>> block_list_;
    std::vector<Session> session_stack_;  // not using std::stack, because we
                                          // need check account while deleting
    void add(User user);

   public:
    int cur_privilege();
    UsersManager()
        : file_manager_("users.dat"),
          block_list_("user_head.dat", "user_body.dat") {
        if (file_manager_.empty()) {
            User root;
            root.userID = "root";
            root.username = "root";
            root.password = "sjtu";
            root.privilege = 7;
            add(root);
        }
    }

    void login(FixedString<32> userID, std::optional<FixedString<32>> password);
    void logout();
    void useradd(FixedString<32> userID, FixedString<32> password,
                 FixedString<32> username, int privilege);
    void changePassword(FixedString<32> userID,
                        std::optional<FixedString<32>> CurrentPassword,
                        FixedString<32> NewPassword);
    void remove(FixedString<32> userID);
};