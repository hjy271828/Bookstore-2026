#pragma once
#include "Type.hpp"
#include "FileManager.hpp"
#include "BlockList.hpp"

class BooksManager {
   private:
    FileManager<Book> book_file_;
    BlockList<int, FixedString<20>> isbn_index_;
    BlockList<int, FixedString<240>> bookname_index_;
    BlockList<int, FixedString<240>> author_index_;
    BlockList<int, FixedString<240>> keyword_index_;

    int findBookNo(const FixedString<20>& isbn);

   public:
    BooksManager()
        : book_file_("data/books.dat"),
          isbn_index_("data/isbn_head.dat", "data/isbn_body.dat"),
          bookname_index_("data/book_name_head.dat", "data/book_name_body.dat"),
          author_index_("data/author_head.dat", "data/author_body.dat"),
          keyword_index_("data/keyword_head.dat", "data/keyword_body.dat") {}

    int findOrCreate(const FixedString<20>& isbn);
    std::vector<Book> show(const BookFilter& filter);
    void modify(int bookNo, const BookChanges& changes);
    Transaction buy(const FixedString<20>& isbn, size_t quantity);
    Transaction importBooks(int bookNo, size_t quantity, size_t cost);
    FixedString<20> getISBN(int bookNo);
};