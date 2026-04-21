#pragma once

#include <concepts>
#include <iterator>

#include "book.hpp"

namespace bookdb {

template <typename T>
concept BookContainerLike = requires(T t, bookdb::Book b) {
    t.clear();
    t.size();
    t.begin();
    t.end();
    t.rbegin();
    t.rend();
    t.push_back(b);
    t.emplace_back(b);
};

template <typename T>
concept BookIterator = std::input_iterator<T>;

template <typename S, typename I>
concept BookSentinel = std::sentinel_for<S, I>;

template <typename P>
concept BookPredicate = requires(P p, bookdb::Book &book) {
    { p(book) } -> std::convertible_to<bool>;
};

template <typename C>
concept BookComparator = requires(C c, bookdb::Book &lhs, bookdb::Book &rhs) {
    { c(lhs, rhs) } -> std::convertible_to<bool>;
};

}  // namespace bookdb