#pragma once

#include "book.hpp"
#include <algorithm>

namespace bookdb::comp {

struct LessByAuthor {
    bool operator()(const Book &lhs, const Book &rhs) {
        return std::lexicographical_compare(lhs.author.begin(), lhs.author.end(), rhs.author.begin(), rhs.author.end());
    }
};

struct LessByTitle {
    bool operator()(const Book &lhs, const Book &rhs) {
        return std::lexicographical_compare(lhs.title.begin(), lhs.title.end(), rhs.title.begin(), rhs.title.end());
    }
};

struct LessByYear {
    bool operator()(const Book &lhs, const Book &rhs) { return lhs.year < rhs.year; }
};

struct LessByPopularity {
    bool operator()(const Book &lhs, const Book &rhs) { return lhs.read_count < rhs.read_count; }
};

struct LessByRating {
    bool operator()(const Book &lhs, const Book &rhs) { return lhs.rating < rhs.rating; }
};

struct LessByGenre {
    bool operator()(const Book &lhs, const Book &rhs) { return lhs.genre < rhs.genre; }
};

}  // namespace bookdb::comp