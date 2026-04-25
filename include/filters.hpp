#pragma once

#include <algorithm>
#include <functional>

#include "book.hpp"
#include "concepts.hpp"

namespace bookdb {

auto YearBetween(int a, int b) {
    return [a, b](const Book &book) { return book.year >= a && book.year <= b; };
}

auto RatingAbove(double r) {
    return [r](const Book &book) { return book.rating > r; };
}
auto GenreIs(Genre g) {
    return [g](const Book &book) { return book.genre == g; };
}

template <BookPredicate... Preds>
auto all_of(Preds... predicates) {
    return [=](const Book &b) { return (predicates(b) && ...); };
}

template <BookPredicate... Preds>
auto any_of(Preds... predicates) {
    return [=](const Book &b) { return (predicates(b) || ...); };
}

template <BookIterator Iter, BookPredicate... Preds>
auto filterBooks(Iter first, Iter last, Preds... predicates) {
    using DBBook_ref = std::reference_wrapper<Book>;
    std::vector<DBBook_ref> res;
    auto filter = [=](const Book &b) { return (predicates(b) && ...); };
    for (auto it = first; it != last; it++) {
        if (filter(*it))
            res.push_back(std::ref(*it));
    }
    return res;
}

}  // namespace bookdb