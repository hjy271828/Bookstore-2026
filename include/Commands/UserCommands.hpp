#pragma once
#include "Command.hpp"
#include "../Type.hpp"
#include <optional>

class LoginCommand : public Command {
   private:
    FixedString<30> userID;
    std::optional<FixedString<30>> password;

   public:
    LoginCommand(FixedString<30> userID,
                 std::optional<FixedString<30>> password)
        : userID(userID), password(password) {}
    int requiredPrivilege() const override;
    void execute(Server& server) override;
    ~LoginCommand() override;
};

class LogoutCommand : public Command {
   private:
   public:
    int requiredPrivilege() const override;
    void execute(Server& server) override;
    ~LogoutCommand() override;
};

class RegisterCommand : public Command {
   private:
    FixedString<30> userID;
    FixedString<30> password;
    FixedString<30> username;

   public:
    RegisterCommand(FixedString<30> userID, FixedString<30> password,
                    FixedString<30> username)
        : userID(userID), password(password), username(username) {}
    int requiredPrivilege() const override;
    void execute(Server& server) override;
    ~RegisterCommand() override;
};

class PasswdCommand : public Command {
   private:
    FixedString<30> userID;
    FixedString<30> NewPassword;
    std::optional<FixedString<30>> CurrentPassword;

   public:
    PasswdCommand(FixedString<30> userID,
                  std::optional<FixedString<30>> CurrentPassword,
                  FixedString<30> NewPassword)
        : userID(userID),
          NewPassword(NewPassword),
          CurrentPassword(CurrentPassword) {}
    int requiredPrivilege() const override;
    void execute(Server& server) override;
    ~PasswdCommand() override;
};

class UserAddCommand : public Command {
   private:
    FixedString<30> userID;
    FixedString<30> password;
    FixedString<30> username;
    int privilege;

   public:
    UserAddCommand(FixedString<30> userID, FixedString<30> password,
                   int privilege, FixedString<30> username)
        : userID(userID),
          password(password),
          username(username),
          privilege(privilege) {}
    int requiredPrivilege() const override;
    void execute(Server& server) override;
    ~UserAddCommand() override;
};

class DeleteCommand : public Command {
   private:
    FixedString<30> userID;

   public:
    DeleteCommand(FixedString<30> userID) : userID(userID) {}
    int requiredPrivilege() const override;
    void execute(Server& server) override;
    ~DeleteCommand() override;
};