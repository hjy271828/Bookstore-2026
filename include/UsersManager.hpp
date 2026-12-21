#pragma once
#include <string>
#include "Type.hpp"
#include "FileManager.hpp"
#include "BlockList.hpp"
#include <optional>

class UsersManager {
   private:
    FileManager<User> file_manager_;
    BlockList<int, FixedString<30>> block_list_;
    static std::vector<Session>
        session_stack_;  // not using std::stack, because we
                         // need check account while deleting
    void add(User user);

   public:
    static int cur_privilege();
    UsersManager()
        : file_manager_("data/users.dat"),
          block_list_("data/user_head.dat", "data/user_body.dat") {
        if (file_manager_.empty()) {
            User root;
            root.userID = "root";
            root.username = "root";
            root.password = "sjtu";
            root.privilege = 7;
            add(root);
        }
    }

    void login(FixedString<30> userID, std::optional<FixedString<30>> password);
    void logout();
    void useradd(FixedString<30> userID, FixedString<30> password,
                 FixedString<30> username, int privilege);
    void changePassword(FixedString<30> userID,
                        std::optional<FixedString<30>> CurrentPassword,
                        FixedString<30> NewPassword);
    void remove(FixedString<30> userID);

    static int selectedBookNo();
    void selectBook(int bookNo);
};