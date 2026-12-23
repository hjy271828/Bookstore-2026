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
};

class ReportFinanceCommand : public Command {
   public:
    ReportFinanceCommand() {}
    int requiredPrivilege() const override;
    void execute(Server& server) override;
    ~ReportFinanceCommand() override;
};

class ReportEmployeeCommand : public Command {
   public:
    ReportEmployeeCommand() {}
    int requiredPrivilege() const override;
    void execute(Server& server) override;
    ~ReportEmployeeCommand() override;
};
class LogCommand : public Command {
   public:
    LogCommand() {}
    int requiredPrivilege() const override;
    void execute(Server& server) override;
    ~LogCommand() override;
};