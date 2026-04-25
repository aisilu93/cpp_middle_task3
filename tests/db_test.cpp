#include "../include/book_database.hpp"
#include "../include/comparators.hpp"
#include "../include/statsistics.hpp"
#include <gtest/gtest.h>

using namespace bookdb;

TEST(BookDatabase, EmptyDatabase) {
    BookDatabase db;
    EXPECT_TRUE(db.empty());
    EXPECT_EQ(db.size(), 0u);
    EXPECT_TRUE(db.GetBooks().empty());
    EXPECT_TRUE(db.GetAuthors().empty());
}

TEST(BookDatabase, PushBackAndAccess) {
    BookDatabase db;
    Book b1("Author1", "Title1", 2000, Genre::Fiction, 4.5, 15);
    Book b2("Author2", "Title2", 2010, Genre::SciFi, 3.8, 234);

    db.PushBack(b1);
    db.PushBack(b2);

    EXPECT_EQ(db.size(), 2u);
    auto books = db.GetBooks();
    EXPECT_EQ(books.size(), 2u);
    EXPECT_EQ(db.GetAuthors().size(), 2u);
}

TEST(BookDatabase, InitDuplicateAuthors) {
    bookdb::BookDatabase db{bookdb::Book{"A", "T1", 2000, bookdb::Genre::Fiction, 4.0, 654},
                            bookdb::Book{"A", "T2", 2010, bookdb::Genre::SciFi, 3.5, 754},
                            bookdb::Book{"A", "T3", 2020, bookdb::Genre::Mystery, 5.0, 4}};

    EXPECT_EQ(db.size(), 3u);
    EXPECT_EQ(db.GetAuthors().size(), 1u);
}

TEST(BookDatabase, InitEdgeValues) {
    bookdb::BookDatabase db{bookdb::Book{"", "", 0, bookdb::Genre::Unknown, 0.0, 0},
                            bookdb::Book{"Author", "Title", -1000, bookdb::Genre::Fiction, -1.0, -10}};

    EXPECT_EQ(db.size(), 2u);

    EXPECT_NO_THROW({
        for (const auto &b : db.GetBooks()) {
            (void)b;
        }
    });
}

TEST(BookDatabase, GetTopNByRating) {
    bookdb::BookDatabase db;
    bookdb::Book b1{"A", "T1", 2000, bookdb::Genre::Fiction, 4.0, 1};
    bookdb::Book b2{"B", "T2", 2000, bookdb::Genre::Fiction, 4.9, 2};
    bookdb::Book b3{"C", "T3", 2000, bookdb::Genre::Fiction, 3.0, 3};

    db.PushBack(b1);
    db.PushBack(b2);
    db.PushBack(b3);

    auto top = getTopNBy(db, 2, bookdb::comp::LessByRating{});
    ASSERT_EQ(top.size(), 2u);
    EXPECT_EQ(top[0].get().rating, 4.9);
    EXPECT_EQ(top[1].get().rating, 4.0);
}
