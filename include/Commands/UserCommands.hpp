#pragma once
#include "Command.hpp"
#include "Type.hpp"
#include <optional>

class LoginCommand : public Command {
   private:
    FixedString<30> userID;
    std::optional<FixedString<30>> password;

   public:
    LoginCommand(const FixedString<30>& userID,
                 const std::optional<FixedString<30>>& password)
        : userID(userID), password(password) {}
    int requiredPrivilege() const override;
    void execute(Server& server) override;
    ~LoginCommand() override;
    void fillOperation(Operation& op, Server& server) const override;
};

class LogoutCommand : public Command {
   private:
   public:
    int requiredPrivilege() const override;
    void execute(Server& server) override;
    ~LogoutCommand() override;
    void fillOperation(Operation& op, Server& server) const override;
};

class RegisterCommand : public Command {
   private:
    FixedString<30> userID;
    FixedString<30> password;
    FixedString<30> username;

   public:
    RegisterCommand(const FixedString<30>& userID,
                    const FixedString<30>& password,
                    const FixedString<30>& username)
        : userID(userID), password(password), username(username) {}
    int requiredPrivilege() const override;
    void execute(Server& server) override;
    ~RegisterCommand() override;
    void fillOperation(Operation& op, Server& server) const override;
};

class PasswdCommand : public Command {
   private:
    FixedString<30> userID;
    FixedString<30> NewPassword;
    std::optional<FixedString<30>> CurrentPassword;

   public:
    PasswdCommand(const FixedString<30>& userID,
                  const std::optional<FixedString<30>>& CurrentPassword,
                  const FixedString<30>& NewPassword)
        : userID(userID),
          NewPassword(NewPassword),
          CurrentPassword(CurrentPassword) {}
    int requiredPrivilege() const override;
    void execute(Server& server) override;
    ~PasswdCommand() override;
    void fillOperation(Operation& op, Server& server) const override;
};

class UserAddCommand : public Command {
   private:
    FixedString<30> userID;
    FixedString<30> password;
    FixedString<30> username;
    int privilege;

   public:
    UserAddCommand(const FixedString<30>& userID,
                   const FixedString<30>& password, int privilege,
                   const FixedString<30>& username)
        : userID(userID),
          password(password),
          username(username),
          privilege(privilege) {}
    int requiredPrivilege() const override;
    void execute(Server& server) override;
    ~UserAddCommand() override;
    void fillOperation(Operation& op, Server& server) const override;
};

class DeleteCommand : public Command {
   private:
    FixedString<30> userID;

   public:
    DeleteCommand(const FixedString<30>& userID) : userID(userID) {}
    int requiredPrivilege() const override;
    void execute(Server& server) override;
    ~DeleteCommand() override;
    void fillOperation(Operation& op, Server& server) const override;
};