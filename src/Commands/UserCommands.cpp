#include "Commands/UserCommands.hpp"
#include "UsersManager.hpp"
#include "Exception.hpp"

int LoginCommand::requiredPrivilege() const { return 0; }
void LoginCommand::execute(Server& server) {
    server.user().login(userID, password);
}
LoginCommand::~LoginCommand() {}

int LogoutCommand::requiredPrivilege() const { return 1; }
void LogoutCommand::execute(Server& server) { server.user().logout(); }
LogoutCommand::~LogoutCommand() {};

int RegisterCommand::requiredPrivilege() const { return 0; }
void RegisterCommand::execute(Server& server) {
    server.user().useradd(userID, password, username, 1);
}
RegisterCommand::~RegisterCommand() {}

int UserAddCommand::requiredPrivilege() const { return 3; }
void UserAddCommand::execute(Server& server) {
    if (UsersManager::cur_privilege() <= privilege) {
        throw Error("Invalid");
    }
    server.user().useradd(userID, password, username, privilege);
}
UserAddCommand::~UserAddCommand() {}

int DeleteCommand::requiredPrivilege() const { return 7; }
void DeleteCommand::execute(Server& server) { server.user().remove(userID); }
DeleteCommand::~DeleteCommand() {}


int PasswdCommand::requiredPrivilege() const { return 1; }
void PasswdCommand::execute(Server& server) {
    server.user().changePassword(userID, CurrentPassword, NewPassword);
}
PasswdCommand::~PasswdCommand() {}