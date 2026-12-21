#include "BooksManager.hpp"
#include "UsersManager.hpp"
#include "Exception.hpp"

int BooksManager::findOrCreate(const FixedString<20>& isbn) {
    std::vector<int> find_in_existing = isbn_index_.findIndex(isbn);
    if (find_in_existing.empty()) {
        Book new_book;
        new_book.isbn = isbn;
        int bookNo = book_file_.append(new_book);
        isbn_index_.insertData({bookNo, isbn});
        return bookNo;
    } else {
        return find_in_existing[0];
    }
}

void BooksManager::modify(int bookNo, const BookChanges& changes) {
    if (UsersManager::selectedBookNo() == -1) {
        throw Error("Invalid");
    }
}