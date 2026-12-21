#include "BooksManager.hpp"
#include "Exception.hpp"
#include "Utils.hpp"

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
            std::vector<FixedString<60>> old_keywords =
                splitKeywords(old_book.keyword);
            std::vector<FixedString<60>> new_keywords =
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