#include "BooksManager.hpp"
#include "UsersManager.hpp"
#include "Exception.hpp"
#include "Utils.hpp"
#include <algorithm>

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
    Book old_book = book_file_.read(bookNo);
    Book new_book = old_book;
    if (changes.isbn.has_value()) {
        std::vector<int> find_isbn_in_existing =
            isbn_index_.findIndex(changes.isbn.value());
        if (!find_isbn_in_existing.empty()) {
            throw Error("Invalid");
        }
    }

    if (changes.isbn.has_value()) {
        new_book.isbn = changes.isbn.value();
        isbn_index_.deleteData({bookNo, old_book.isbn});
        isbn_index_.insertData({bookNo, new_book.isbn});
    }

    if (changes.bookName.has_value()) {
        new_book.bookName = changes.bookName.value();
        if (old_book.bookName != new_book.bookName) {
            if (old_book.bookName.size() > 0) {
                bookname_index_.deleteData({bookNo, old_book.bookName});
            }
            bookname_index_.insertData({bookNo, new_book.bookName});
        }
    }
    if (changes.author.has_value()) {
        new_book.author = changes.author.value();
        if (new_book.author != old_book.author) {
            if (old_book.author.size() > 0) {
                author_index_.deleteData({bookNo, old_book.author});
            }
            author_index_.insertData({bookNo, new_book.author});
        }
    }
    if (changes.keyword.has_value()) {
        new_book.keyword = changes.keyword.value();
        if (new_book.keyword != old_book.keyword) {
            std::vector<FixedString<240>> old_keywords =
                splitKeywords(old_book.keyword);
            std::vector<FixedString<240>> new_keywords =
                splitKeywords(new_book.keyword);
            int old_keywords_cnt = old_keywords.size();
            int new_keywords_cnt = new_keywords.size();
            for (int i = 0; i < old_keywords_cnt; ++i) {
                keyword_index_.deleteData({bookNo, old_keywords[i]});
            }
            for (int i = 0; i < new_keywords_cnt; ++i) {
                keyword_index_.insertData({bookNo, new_keywords[i]});
            }
        }
    }
    if (changes.price.has_value()) {
        new_book.price = changes.price.value();
    }
    book_file_.write(bookNo, new_book);
}

std::vector<Book> BooksManager::show(const BookFilter& filter) {
    std::vector<Book> found_books;
    std::vector<int> found_bookNo;
    std::vector<FixedString<240>> splited_keywords;
    switch (filter.filterType) {
        case BookFilterType::ISBN:
            found_bookNo =
                isbn_index_.findIndex(std::get<FixedString<20>>(filter.value));
            break;
        case BookFilterType::AUTHOR:
            found_bookNo = author_index_.findIndex(
                std::get<FixedString<240>>(filter.value));
            break;
        case BookFilterType::BOOKNAME:
            found_bookNo = bookname_index_.findIndex(
                std::get<FixedString<240>>(filter.value));
            break;
        case BookFilterType::KEYWORD:
            splited_keywords =
                splitKeywords(std::get<FixedString<240>>(filter.value));
            if (splited_keywords.size() == 0 || splited_keywords.size() > 1) {
                throw Error("Invalid");
            }
            found_bookNo = keyword_index_.findIndex(splited_keywords[0]);
            break;
        case BookFilterType::ALL:
            found_bookNo = isbn_index_.findAll();
            break;
    }
    int found_cnt = found_bookNo.size();
    for (int i = 0; i < found_cnt; ++i) {
        found_books.push_back(book_file_.read(found_bookNo[i]));
    }
    std::sort(found_books.begin(), found_books.end(),
              [](const auto& book_a, const auto& book_b) {
                  return book_a.isbn < book_b.isbn;
              });
    return found_books;
}

Transaction BooksManager::buy(const FixedString<20>& isbn, size_t quantity) {
    if (quantity == 0) {
        throw Error("Invalid");
    }
    Transaction transaction;
    std::vector<int> found_bookNo = isbn_index_.findIndex(isbn);
    if (found_bookNo.empty() || found_bookNo.size() > 1) {
        throw Error("Invalid");
    }
    int bookNo = found_bookNo[0];
    Book cur_book = book_file_.read(bookNo);
    if (cur_book.inventory < quantity) {
        throw Error("Invalid");
    }
    cur_book.inventory -= quantity;
    book_file_.write(bookNo, cur_book);
    transaction.isbn = isbn;
    transaction.totalCost = quantity * cur_book.price;
    transaction.type = CommandType::BOOK_BUY;
    transaction.quantity = quantity;
    return transaction;
}

Transaction BooksManager::importBooks(int bookNo, size_t quantity,
                                      size_t cost) {
    Transaction transaction;
    if (quantity == 0 || cost == 0) {
        throw Error("Invalid");
    }
    Book cur_book = book_file_.read(bookNo);
    cur_book.inventory += quantity;
    book_file_.write(bookNo, cur_book);
    transaction.quantity = quantity;
    transaction.isbn = cur_book.isbn;
    transaction.type = CommandType::BOOK_IMPORT;
    transaction.totalCost = cost;
    return transaction;
}

FixedString<20> BooksManager::getISBN(int bookNo) {
    if (bookNo == -1) {
        throw Error("Invalid");
    }
    return book_file_.read(bookNo).isbn;
}