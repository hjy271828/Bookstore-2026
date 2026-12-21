#include "Commands/BookCommands.hpp"
#include "BooksManager.hpp"

int SelectCommand::requiredPrivilege() const { return 3; }
void SelectCommand::execute(Server& server) {
    int bookNo = server.book().findOrCreate(isbn);
    server.user().selectBook(bookNo);
}
SelectCommand::~SelectCommand() {}
