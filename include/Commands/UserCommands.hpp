#pragma once
#include "../Command.hpp"
#include "../Type.hpp"
#include <optional>

class LoginCommand : public Command {
   private:
    FixedString<32> userID;
    std::optional<FixedString<32>> password;

   public:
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
    FixedString<32> userID;
    FixedString<32> password;
    FixedString<32> username;

   public:
    int requiredPrivilege() const override;
    void execute(Server& server) override;
    ~RegisterCommand() override;
};

class PasswdCommand : public Command {
   private:
   public:
    int requiredPrivilege() const override;
    void execute(Server& server) override;
    ~PasswdCommand() override;
};

class UserAddCommand : public Command {
   private:
    FixedString<32> userID;
    FixedString<32> password;
    FixedString<32> username;
    int privilege;

   public:
    int requiredPrivilege() const override;
    void execute(Server& server) override;
    ~UserAddCommand() override;
};

class DeleteCommand : public Command {
   private:
    FixedString<32> userID;

   public:
    int requiredPrivilege() const override;
    void execute(Server& server) override;
    ~DeleteCommand() override;
};