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

int ShowCommand::requiredPrivilege() const { return 1; }
void ShowCommand::execute(Server& server) {
    std::vector<Book> found_books = server.book().show(filter);
    int found_cnt = found_books.size();
    for (int i = 0; i < found_cnt; ++i) {
        std::cout << found_books[i].isbn << "\t" << found_books[i].bookName
                  << "\t" << found_books[i].author << "\t"
                  << found_books[i].keyword << "\t" << found_books[i].price
                  << "\t" << found_books[i].inventory << "\n";
    }
}