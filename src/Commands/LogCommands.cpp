#include "Commands/LogCommands.hpp"
#include "LogManager.hpp"

int ShowFinanceCommand::requiredPrivilege() const { return 7; }
void ShowFinanceCommand::execute(Server& server) {
    server.log().showFinance(count);
}
ShowFinanceCommand::~ShowFinanceCommand() {}

int ReportFinanceCommand::requiredPrivilege() const { return 7; }
void ReportFinanceCommand::execute(Server& server) {
    // TODD
}
ReportFinanceCommand::~ReportFinanceCommand() {}

int ReportEmployeeCommand::requiredPrivilege() const { return 7; }
void ReportEmployeeCommand::execute(Server& server) {
    // TODD
}
ReportEmployeeCommand::~ReportEmployeeCommand() {}

int LogCommand::requiredPrivilege() const { return 7; }
void LogCommand::execute(Server& server) {
    // TODD
}
LogCommand::~LogCommand() {}