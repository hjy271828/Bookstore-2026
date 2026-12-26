#include "Commands/LogCommands.hpp"
#include "LogManager.hpp"

int ShowFinanceCommand::requiredPrivilege() const { return 7; }
void ShowFinanceCommand::execute(Server& server) {
    server.log().showFinance(count);
}
ShowFinanceCommand::~ShowFinanceCommand() {}
void ShowFinanceCommand::fillOperation(Operation& op, Server& server) const {
    op.type = CommandType::LOG_SHOW_FINANCE;
    if (!count.has_value()) {
        op.args = FixedString<256>("count=all");
    } else {
        op.args = FixedString<256>("count=" + std::to_string(count.value()));
    }
}

int ReportFinanceCommand::requiredPrivilege() const { return 7; }
void ReportFinanceCommand::execute(Server& server) {
    server.log().reportFinance();
}
ReportFinanceCommand::~ReportFinanceCommand() {}
void ReportFinanceCommand::fillOperation(Operation& op, Server& server) const {
    op.type = CommandType::LOG_REPORT_FINANCE;
}

int ReportEmployeeCommand::requiredPrivilege() const { return 7; }
void ReportEmployeeCommand::execute(Server& server) {
    server.log().reportEmployee();
}
ReportEmployeeCommand::~ReportEmployeeCommand() {}
void ReportEmployeeCommand::fillOperation(Operation& op, Server& server) const {
    op.type = CommandType::LOG_REPORT_EMPLOYEE;
}

int LogCommand::requiredPrivilege() const { return 7; }
void LogCommand::execute(Server& server) { server.log().showLog(); }
LogCommand::~LogCommand() {}
void LogCommand::fillOperation(Operation& op, Server& server) const {
    op.type = CommandType::LOG_SHOW;
}