#pragma once
#include "Command.hpp"

class ShowFinanceCommand : public Command {
   private:
    std::optional<int> count;

   public:
    ShowFinanceCommand(std::optional<size_t> count) : count(count) {}
    int requiredPrivilege() const override;
    void execute(Server& server) override;
    ~ShowFinanceCommand() override;
    void fillOperation(Operation& op, Server& server) const override;
};

class ReportFinanceCommand : public Command {
   public:
    ReportFinanceCommand() {}
    int requiredPrivilege() const override;
    void execute(Server& server) override;
    ~ReportFinanceCommand() override;
    void fillOperation(Operation& op, Server& server) const override;
};

class ReportEmployeeCommand : public Command {
   public:
    ReportEmployeeCommand() {}
    int requiredPrivilege() const override;
    void execute(Server& server) override;
    ~ReportEmployeeCommand() override;
    void fillOperation(Operation& op, Server& server) const override;
};
class LogCommand : public Command {
   public:
    LogCommand() {}
    int requiredPrivilege() const override;
    void execute(Server& server) override;
    ~LogCommand() override;
    void fillOperation(Operation& op, Server& server) const override;
};