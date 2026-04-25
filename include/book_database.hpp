#pragma once

#include <functional>
#include <print>
#include <string>
#include <string_view>
#include <unordered_set>
#include <vector>

#include "book.hpp"
#include "concepts.hpp"
#include "heterogeneous_lookup.hpp"

namespace bookdb {

template <BookContainerLike BookContainer = std::vector<Book>>
class BookDatabase {
public:
    // Type aliases
    using value_type = Book;
    using allocator_type = typename BookContainer::allocator_type;
    using size_type = std::size_t;
    using difference_type = std::ptrdiff_t;
    using reference = value_type &;
    using const_reference = const value_type &;
    using pointer = value_type *;
    using const_pointer = const value_type *;
    using iterator = typename BookContainer::iterator;
    using const_iterator = typename BookContainer::const_iterator;
    using reverse_iterator = typename BookContainer::reverse_iterator;
    using const_reverse_iterator = typename BookContainer::const_reverse_iterator;
    using AuthorContainer = std::unordered_set<std::string, TransparentStringHash>;

    BookDatabase() = default;

    BookDatabase(std::initializer_list<Book> books) {
        for (const auto &book : books) {
            EmplaceBack(book);
        }
    }

    void Clear() {
        books_.clear();
        authors_.clear();
    }

    const BookContainer &GetBooks() const { return books_; }

    const AuthorContainer &GetAuthors() const { return authors_; }

    void PushBack(const Book &book) {
        books_.push_back(book);
        auto [it, _] = authors_.insert(std::string(book.author));
        auto &new_book = books_.back();
        new_book.author = *it;
    }

    template <typename... Args>
        requires std::constructible_from<Book, Args...>
    void EmplaceBack(Args &&...args) {
        books_.emplace_back(std::forward<Args>(args)...);
        auto &emplaced = books_.back();
        auto [it, _] = authors_.insert(std::string(emplaced.author));
        emplaced.author = *it;
    }

    // Standard container interface methods
    size_t size() const { return books_.size(); }
    bool empty() const { return books_.empty(); }

    iterator begin() { return books_.begin(); }
    iterator end() { return books_.end(); }

    const_iterator begin() const { return books_.begin(); }
    const_iterator end() const { return books_.end(); }
    const_iterator cbegin() const { return books_.cbegin(); }
    const_iterator cend() const { return books_.cend(); }

    reverse_iterator rbegin() { return books_.rbegin(); }
    reverse_iterator rend() { return books_.rend(); }

    const_reverse_iterator rbegin() const { return books_.rbegin(); }
    const_reverse_iterator rend() const { return books_.rend(); }
    const_reverse_iterator rcbegin() { return books_.rcbegin(); }
    const_reverse_iterator rcend() { return books_.rcend(); }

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
