#pragma once

#include <flat_set>
#include <functional>
#include <print>
#include <string>
#include <string_view>
#include <vector>

#include "book.hpp"
#include "concepts.hpp"
#include "heterogeneous_lookup.hpp"

namespace bookdb {

template <BookContainerLike BookContainer = std::vector<Book>>
class BookDatabase {
public:
    // Type aliases
    using AuthorContainer = std::flat_set<std::string, TransparentStringLess>;
    using DBIterator = BookContainer::iterator;
    using DBIterator_const = BookContainer::const_iterator;
    using DBIterator_reverse = BookContainer::reverse_iterator;

    BookDatabase() = default;

    BookDatabase(std::initializer_list<Book> books) {
        for (auto book : books) {
            EmplaceBack(book);
        }
    }

    void Clear() {
        books_.clear();
        authors_.clear();
    }

    const BookContainer &GetBooks() const { return books_; }

    const AuthorContainer &GetAuthors() const { return authors_; }

    void PushBack(Book &book) {
        auto [it, _] = authors_.insert(book.author);
        book.author = *it;
        books_.push_back(book);
    }

    Book &EmplaceBack(Book &book) {
        auto [it, _] = authors_.insert(book.author);
        book.author = *it;
        return books_.emplace_back(book);
    }

    Book &EmplaceBack(std::string_view _title, std::string_view _author, int _year, Genre _genre, double _rating,
                      int _read_count) {
        Book book(_author, _title, _genre, _year, _rating, _read_count);
        auto [it, _] = authors_.insert(book.author);
        book.author = *it;
        return books_.emplace_back(book);
    }

    // Standard container interface methods
    size_t size() const { return books_.size(); }
    bool empty() const { return books_.empty(); }
    DBIterator begin() { return books_.begin(); }
    DBIterator end() { return books_.end(); }
    DBIterator_const begin() const { return books_.begin(); }
    DBIterator_const end() const { return books_.end(); }
    DBIterator_reverse rbegin() { return books_.rbegin(); }
    DBIterator_reverse rend() { return books_.rend(); }
    DBIterator_const cbegin() const { return books_.cbegin(); }
    DBIterator_const cend() const { return books_.cend(); }

private:
    BookContainer books_;
    AuthorContainer authors_;
};

}  // namespace bookdb

namespace std {
template <>
struct formatter<bookdb::BookDatabase<std::vector<bookdb::Book>>> {
    template <typename FormatContext>
    auto format(const bookdb::BookDatabase<std::vector<bookdb::Book>> &db, FormatContext &fc) const {

        // Раскомментируйте, когда bookdb::BookDatabase поддержит интерфейсы, доступные стандартным контейнерам
        //(size/begin/...)

        format_to(fc.out(), "BookDatabase (size = {}): ", db.size());

        format_to(fc.out(), "Books:\n");
        for (const auto &book : db.GetBooks()) {
            format_to(fc.out(), "- {}\n", book);
        }

        format_to(fc.out(), "Authors:\n");
        for (const auto &author : db.GetAuthors()) {
            format_to(fc.out(), "- {}\n", author);
        }

        return fc.out();
    }

    constexpr auto parse(format_parse_context &ctx) {
        return ctx.begin();  // Просто игнорируем пользовательский формат
    }
};
}  // namespace std
