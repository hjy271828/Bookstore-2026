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
    void add(const User& user);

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

    void login(const FixedString<30>& userID,
               const std::optional<FixedString<30>>& password);
    void logout();
    void useradd(const FixedString<30>& userID, const FixedString<30>& password,
                 const FixedString<30>& username, int privilege);
    void changePassword(const FixedString<30>& userID,
                        const std::optional<FixedString<30>>& CurrentPassword,
                        const FixedString<30>& NewPassword);
    void remove(const FixedString<30>& userID);

    static int selectedBookNo();
    void selectBook(int bookNo);
    FixedString<30> curUserID();
    bool isGuest();
};