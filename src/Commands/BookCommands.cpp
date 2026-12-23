#include "Commands/BookCommands.hpp"
#include "BooksManager.hpp"
#include "LogManager.hpp"
#include "Exception.hpp"
#include <iomanip>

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
ModifyCommand::~ModifyCommand() {}

int ShowCommand::requiredPrivilege() const { return 1; }
void ShowCommand::execute(Server& server) {
    std::vector<Book> found_books = server.book().show(filter);
    int found_cnt = found_books.size();
    if (found_cnt == 0) {
        std::cout << '\n';
        return;
    }
    for (int i = 0; i < found_cnt; ++i) {
        std::cout << found_books[i].isbn << "\t" << found_books[i].bookName
                  << "\t" << found_books[i].author << "\t"
                  << found_books[i].keyword << "\t" << std::fixed
                  << std::setprecision(2) << (double)found_books[i].price / 100
                  << "\t" << std::fixed << std::setprecision(0)
                  << found_books[i].inventory << "\n";
    }
}
ShowCommand::~ShowCommand() {}

int BuyCommand::requiredPrivilege() const { return 1; }
void BuyCommand::execute(Server& server) {
    if (quantity == 0) {
        throw Error("Invalid");
    }
    Transaction transaction = server.book().buy(isbn, quantity);
    transaction.userID = server.user().curUserID();
    std::cout << std::fixed << std::setprecision(2)
              << (double)transaction.totalCost / 100 << '\n';
    server.log().addTransaction(transaction);
}
BuyCommand::~BuyCommand() {}

int ImportCommand::requiredPrivilege() const { return 3; }
void ImportCommand::execute(Server& server) {
    if (quantity == 0 || cost == 0) {
        throw Error("Invalid");
    }
    int bookNo = server.user().selectedBookNo();
    if (bookNo == -1) {
        throw Error("Invalid");
    }
    Transaction transaction = server.book().importBooks(bookNo, quantity, cost);
    transaction.userID = server.user().curUserID();
    server.log().addTransaction(transaction);
}
ImportCommand::~ImportCommand() {}