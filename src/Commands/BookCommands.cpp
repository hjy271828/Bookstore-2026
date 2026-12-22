#include "Commands/BookCommands.hpp"
#include "BooksManager.hpp"
#include "Exception.hpp"

int SelectCommand::requiredPrivilege() const { return 3; }
void SelectCommand::execute(Server& server) {
    int bookNo = server.book().findOrCreate(isbn);
    server.user().selectBook(bookNo);
}
SelectCommand::~SelectCommand() {}

int ModifyCommand::requiredPrivilege() const { return 3; }
void ModifyCommand::execute(Server& server) {
    int bookNo = server.user().selectedBookNo();
    if (bookNo == -1) {
        throw Error("Invalid");
    }
    server.book().modify(bookNo, changes);
}
