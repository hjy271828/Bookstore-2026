#include "Commands/UserCommands.hpp"
#include "UsersManager.hpp"
#include "Exception.hpp"

int LoginCommand::requiredPrivilege() const { return 0; }
void LoginCommand::execute(Server& server) {
    server.user().login(userID, password);
}
LoginCommand::~LoginCommand() {}
void LoginCommand::fillOperation(Operation& op, Server& server) const {
    op.type = CommandType::USER_SU;
    op.target = FixedString<240>(userID.toString());
}

int LogoutCommand::requiredPrivilege() const { return 1; }
void LogoutCommand::execute(Server& server) { server.user().logout(); }
LogoutCommand::~LogoutCommand() {};
void LogoutCommand::fillOperation(Operation& op, Server& server) const {
    op.type = CommandType::USER_LOGOUT;
}

int RegisterCommand::requiredPrivilege() const { return 0; }
void RegisterCommand::execute(Server& server) {
    server.user().useradd(userID, password, username, 1);
}
RegisterCommand::~RegisterCommand() {}
void RegisterCommand::fillOperation(Operation& op, Server& server) const {
    op.type = CommandType::USER_REGISTER;
    op.target = FixedString<240>(userID.toString());
    op.args = FixedString<256>("username=" + username.toString());
}

int UserAddCommand::requiredPrivilege() const { return 3; }
void UserAddCommand::execute(Server& server) {
    if (UsersManager::cur_privilege() <= privilege) {
        throw Error("Invalid");
    }
    server.user().useradd(userID, password, username, privilege);
}
UserAddCommand::~UserAddCommand() {}
void UserAddCommand::fillOperation(Operation& op, Server& server) const {
    op.type = CommandType::USER_USERADD;
    op.target = FixedString<240>(userID.toString());
    op.args = FixedString<256>("username=" + username.toString() +
                               " privilege=" + std::to_string(privilege));
}

int DeleteCommand::requiredPrivilege() const { return 7; }
void DeleteCommand::execute(Server& server) { server.user().remove(userID); }
DeleteCommand::~DeleteCommand() {}
void DeleteCommand::fillOperation(Operation& op, Server& server) const {
    op.type = CommandType::USER_DELETE;
    op.target = FixedString<240>(userID.toString());
}

int PasswdCommand::requiredPrivilege() const { return 1; }
void PasswdCommand::execute(Server& server) {
    server.user().changePassword(userID, CurrentPassword, NewPassword);
}
PasswdCommand::~PasswdCommand() {}
void PasswdCommand::fillOperation(Operation& op, Server& server) const {
    op.type = CommandType::USER_PASSWD;
    op.target = FixedString<240>(userID.toString());
}