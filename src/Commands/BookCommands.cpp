#include "Commands/BookCommands.hpp"
#include "BooksManager.hpp"
#include "LogManager.hpp"
#include "Exception.hpp"
#include "Utils.hpp"
#include <iomanip>

int SelectCommand::requiredPrivilege() const { return 3; }
void SelectCommand::execute(Server& server) {
    int bookNo = server.book().findOrCreate(isbn);
    server.user().selectBook(bookNo);
}
SelectCommand::~SelectCommand() {}
void SelectCommand::fillOperation(Operation& op, Server& server) const {
    op.type = CommandType::BOOK_SELECT;
    op.target = FixedString<240>(isbn.toString());
}

int ModifyCommand::requiredPrivilege() const { return 3; }
void ModifyCommand::execute(Server& server) {
    int bookNo = server.user().selectedBookNo();
    if (bookNo == -1) {
        throw Error("Invalid");
    }
    server.book().modify(bookNo, changes);
}
ModifyCommand::~ModifyCommand() {}
void ModifyCommand::fillOperation(Operation& op, Server& server) const {
    op.type = CommandType::BOOK_MODIFY;
    int bookNo = server.user().selectedBookNo();
    if (bookNo == -1) {
        throw Error("Invalid");
    }
    op.target = FixedString<240>(server.book().getISBN(bookNo).toString());
    std::string args_str = "";
    if (changes.isbn.has_value()) {
        args_str += "ISBN=";
        args_str += changes.isbn.value().toString();
        args_str += " ";
    }
    if (changes.bookName.has_value()) {
        args_str += "name=";
        args_str += changes.bookName.value().toString();
        args_str += " ";
    }
    if (changes.author.has_value()) {
        args_str += "author=";
        args_str += changes.author.value().toString();
        args_str += " ";
    }
    if (changes.keyword.has_value()) {
        args_str += "keyword=";
        args_str += changes.keyword.value().toString();
        args_str += " ";
    }
    if (changes.price.has_value()) {
        args_str += "price=";
        args_str += std::to_string(changes.price.value());
        args_str += " ";
    }
    op.args = FixedString<256>(args_str);
}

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
void ShowCommand::fillOperation(Operation& op, Server& server) const {
    op.type = CommandType::BOOK_SHOW;
    switch (filter.filterType) {
        case BookFilterType::ISBN:
            op.args = FixedString<256>("filter=ISBN");
            op.target = FixedString<240>(
                std::get<FixedString<20>>(filter.value).toString());
            return;
        case BookFilterType::BOOKNAME:
            op.args = FixedString<256>("filter=name");
            op.target = std::get<FixedString<240>>(filter.value);
            return;
        case BookFilterType::AUTHOR:
            op.args = FixedString<256>("filter=author");
            op.target = std::get<FixedString<240>>(filter.value);
            return;
        case BookFilterType::KEYWORD:
            op.args = FixedString<256>("filter=keyword");
            op.target = std::get<FixedString<240>>(filter.value);
            return;
        case BookFilterType::ALL:
            op.args = FixedString<256>("filter=all");
            return;
        default:
            throw Error("Invalid");
    }
}

int BuyCommand::requiredPrivilege() const { return 1; }
void BuyCommand::execute(Server& server) {
    if (quantity == 0) {
        throw Error("Invalid");
    }
    Transaction transaction = server.book().buy(isbn, quantity);
    transaction.userID = server.user().curUserID();
    transaction.opNo = server.log().nextOperationNo();
    std::cout << std::fixed << std::setprecision(2)
              << (double)transaction.totalCost / 100 << '\n';
    server.log().addTransaction(transaction);
}
BuyCommand::~BuyCommand() {}
void BuyCommand::fillOperation(Operation& op, Server& server) const {
    op.type = CommandType::BOOK_BUY;
    op.target = FixedString<240>(isbn.toString());
    op.args = FixedString<256>("quantity=" + std::to_string(quantity));
}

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
    transaction.opNo = server.log().nextOperationNo();
    server.log().addTransaction(transaction);
}
ImportCommand::~ImportCommand() {}
void ImportCommand::fillOperation(Operation& op, Server& server) const {
    op.type = CommandType::BOOK_IMPORT;
    int bookNo = server.user().selectedBookNo();
    if (bookNo == -1) {
        throw Error("Invalid");
    }
    op.target = FixedString<240>(server.book().getISBN(bookNo).toString());
    op.args = FixedString<256>("quantity=" + std::to_string(quantity) +
                               " cost=" + formatMoney(cost));
}