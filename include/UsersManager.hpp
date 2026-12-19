#pragma once
#include <string>
#include "Type.hpp"
#include "FileManager.hpp"
#include "BlockList.hpp"

class UsersManager {
   private:
    FileManager<User> file_manager_;
    BlockList<int, FixedString<32>> block_list_;
    std::vector<Session> session_stack_;  // not using std::stack, because we
                                          // need check account while deleting
    void add(User user);

   public:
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

    void login(std::string userID, std::string password);
    void logout();
    void useradd(User user);
    void changePassword(std::string userID, std::string CurrentPassword,
                        std::string NewPassword);
    void remove(std::string userID);
};