
#include <gtest/gtest.h>

#include "Database.hpp"

// Проверка получения несуществующей таблицы
TEST(DatabaseTests, GetNonexistentTableThrows)
{
    Database db;

    EXPECT_THROW(db.get("students"), std::invalid_argument);
}

// Проверка создания таблицы
TEST(DatabaseTests, CreateTable)
{
    Database db;

    db.createTable("students");

    EXPECT_EQ(db.get("students").name(), "students");
}

// Проверка повторного создания таблицы
TEST(DatabaseTests, CreateDuplicateTableThrows)
{
    Database db;

    db.createTable("students");

    EXPECT_THROW(
        db.createTable("students"),
        std::invalid_argument
    );
}

// Проверка удаления таблицы
TEST(DatabaseTests, DropTable)
{
    Database db;

    db.createTable("students");
    db.dropTable("students");

    EXPECT_THROW(
        db.get("students"),
        std::invalid_argument
    );
}

// Проверка удаления несуществующей таблицы
TEST(DatabaseTests, DropNonexistentTableThrows)
{
    Database db;

    EXPECT_THROW(
        db.dropTable("students"),
        std::invalid_argument
    );
}

// Проверка создания нескольких таблиц
TEST(DatabaseTests, CreateMultipleTables)
{
    Database db;

    db.createTable("students");
    db.createTable("teachers");
    db.createTable("courses");

    EXPECT_EQ(db.get("students").name(), "students");
    EXPECT_EQ(db.get("teachers").name(), "teachers");
    EXPECT_EQ(db.get("courses").name(), "courses");
}
