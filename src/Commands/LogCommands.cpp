#include "Commands/LogCommands.hpp"
#include "LogManager.hpp"

int ShowFinanceCommand::requiredPrivilege() const { return 7; }
void ShowFinanceCommand::execute(Server& server) {
    server.log().showFinance(count);
}
ShowFinanceCommand::~ShowFinanceCommand() {}
