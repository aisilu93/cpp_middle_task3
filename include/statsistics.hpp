#pragma once

#include <algorithm>
#include <flat_map>
#include <iterator>
#include <random>
#include <stdexcept>
#include <string_view>

#include "book.hpp"
#include "book_database.hpp"
#include "comparators.hpp"
#include "concepts.hpp"
#include "heterogeneous_lookup.hpp"

#include <print>

namespace bookdb {

template <BookContainerLike T, typename Comparator = TransparentStringLess>
auto buildAuthorHistogramFlat(const BookDatabase<T> &cont, Comparator comp = {}) {
    // Функция buildAuthorHistogramFlat должна создавать гистограмму количества книг по авторам,используя один из
    // доступных flat - контейнеров.
    std::flat_map<std::string_view, int, Comparator> res;
    for (const auto &book : cont.GetBooks()) {
        auto it = res.find(book.author);
        if (it == res.end())
            res.emplace(book.author, 1);
        else
            it->second++;
    }
    return res;
}

template <BookIterator Iter>
auto calculateGenreRatings(const Iter first, const Iter last) {
    std::flat_map<Genre, std::pair<double, int>> rating_by_genre;
    for (auto it = first; it != last; ++it) {
        auto [pos, inserted] = rating_by_genre.emplace(it->genre, std::pair{0.0, 0});
        auto &cur = pos->second;
        cur.first += it->rating;
        cur.second++;
    }
    std::flat_map<Genre, double> res;
    for (const auto &[genre, rating] : rating_by_genre) {
        const auto &[sum_rating, count] = rating;
        res.emplace(genre, sum_rating / count);
    }
    return res;
}

template <BookContainerLike T>
double calculateAverageRating(const BookDatabase<T> &cont) {
    // Функция calculateAverageRating должна использовать стандартные алгоритмы для вычисления среднего рейтинга всех
    // книг в библиотеке.
    double res = std::accumulate(cont.cbegin(), cont.cend(), 0.0, [](double a, const Book &b) { return a + b.rating; });
    if (cont.empty())
        return 0.0;
    return res / cont.size();
}

template <BookContainerLike T, typename Comparator>
auto getTopNBy(BookDatabase<T> &cont, int n, Comparator comp) {
    using DBBook_cref = std::reference_wrapper<const Book>;
    std::vector<DBBook_cref> res;
    auto it_middle = cont.size() <= n ? cont.begin() : cont.end() - n;
    std::nth_element(cont.begin(), it_middle, cont.end(), comp);
    std::sort(it_middle, cont.end(), comp);
    for (auto it = it_middle; it != cont.end(); ++it) {
        res.emplace_back(*it);
    }
    std::reverse(res.begin(), res.end());
    return res;
}

}  // namespace bookdb