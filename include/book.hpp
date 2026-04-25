#pragma once

#include "heterogeneous_lookup.hpp"
#include <flat_map>
#include <format>
#include <stdexcept>
#include <string_view>

namespace bookdb {

enum class Genre { Fiction, NonFiction, SciFi, Biography, Mystery, Unknown };

// Ваш код для constexpr преобразования строк в enum::Genre и наоборот здесь

constexpr Genre GenreFromString(std::string_view s) {
    if (s == "Fiction")
        return Genre::Fiction;
    else if (s == "NonFiction")
        return Genre::NonFiction;
    else if (s == "SciFi")
        return Genre::SciFi;
    else if (s == "Biography")
        return Genre::Biography;
    else if (s == "Mystery")
        return Genre::Mystery;
    return Genre::Unknown;
}

struct Book {
    // string_view для экономии памяти, чтобы ссылаться на оригинальную строку, хранящуюся в другом контейнере
    std::string_view author;
    std::string title;

    int year;
    Genre genre;
    double rating;
    int read_count;

    constexpr Book(std::string_view _title, std::string_view _author, int _year, std::string_view _genre,
                   double _rating, int _read_count)
        : author(_author), title(_title), year(_year), rating(_rating), read_count(_read_count) {
        genre = GenreFromString(_genre);
    }

    constexpr Book(std::string_view _title, std::string_view _author, int _year, Genre _genre, double _rating,
                   int _read_count)
        : author(_author), title(_title), genre(_genre), year(_year), rating(_rating), read_count(_read_count) {};
};
}  // namespace bookdb

namespace std {
template <>
struct formatter<bookdb::Genre, char> {
    template <typename FormatContext>
    auto format(const bookdb::Genre g, FormatContext &fc) const {
        std::string genre_str;

        // clang-format off
        using bookdb::Genre;
        switch (g) {
            case Genre::Fiction:    genre_str = "Fiction"; break;
            case Genre::Mystery:    genre_str = "Mystery"; break;
            case Genre::NonFiction: genre_str = "NonFiction"; break;
            case Genre::SciFi:      genre_str = "SciFi"; break;
            case Genre::Biography:  genre_str = "Biography"; break;
            case Genre::Unknown:    genre_str = "Unknown"; break;
            default:
                throw logic_error{"Unsupported bookdb::Genre"};
            }
        // clang-format on
        return format_to(fc.out(), "{}", genre_str);
    }

    constexpr auto parse(format_parse_context &ctx) {
        return ctx.begin();  // Просто игнорируем пользовательский формат
    }
};

template <>
struct formatter<bookdb::Book, char> {
    template <typename FormatContext>
    auto format(const bookdb::Book &book, FormatContext &fc) const {
        return format_to(fc.out(), "\"{}\", {}, {}, {}, {}, {}", book.title, book.author, book.year, book.genre,
                         book.rating, book.read_count);
    }

    constexpr auto parse(format_parse_context &ctx) {
        return ctx.begin();  // Просто игнорируем пользовательский формат
    }
};

template <>
struct formatter<std::flat_map<std::string_view, int, typename bookdb::TransparentStringLess>, char> {
    template <typename FormatContext>
    auto format(const std::flat_map<std::string_view, int, typename bookdb::TransparentStringLess> &fm,
                FormatContext &fc) const {
        auto out = fc.out();
        for (const auto &[key, value] : fm)
            out = format_to(out, "\"{}\": {} \n", key, value);
        return out;
    }

    constexpr auto parse(format_parse_context &ctx) {
        return ctx.begin();  // Просто игнорируем пользовательский формат
    }
};

template <>
struct formatter<std::flat_map<bookdb::Genre, double>, char> {
    template <typename FormatContext>
    auto format(const std::flat_map<bookdb::Genre, double> &fm, FormatContext &fc) const {
        auto out = fc.out();
        for (const auto &[genre, value] : fm)
            out = format_to(out, "\"{}\": {}\n", genre, value);

        return out;
    }

    constexpr auto parse(format_parse_context &ctx) {
        return ctx.begin();  // Просто игнорируем пользовательский формат
    }
};

}  // namespace std
