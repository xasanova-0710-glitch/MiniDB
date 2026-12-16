
#include <gtest/gtest.h>

#include "Table.hpp"
#include "Column.hpp"

// Создание таблицы
TEST(TableTests, CreateTable)
{
    Table table("students");

    EXPECT_EQ(table.name(), "students");
    EXPECT_EQ(table.rowCount(), 0);
}

// Добавление столбцов
TEST(TableTests, AddColumns)
{
    Table table("students");

    table.addColumn(ColumnFactory::create("INT", "id"));
    table.addColumn(ColumnFactory::create("STRING", "name"));

    EXPECT_EQ(table.columns().size(), 2);
    EXPECT_EQ(table.columnIndex("id"), 0);
    EXPECT_EQ(table.columnIndex("name"), 1);
}

// Добавление пустого столбца
TEST(TableTests, AddNullColumnThrows)
{
    Table table("students");

    EXPECT_THROW(
        table.addColumn(nullptr),
        std::invalid_argument
    );
}

// Запрет одинаковых названий столбцов
TEST(TableTests, AddDuplicateColumnThrows)
{
    Table table("students");

    table.addColumn(ColumnFactory::create("INT", "id"));

    EXPECT_THROW(
        table.addColumn(ColumnFactory::create("STRING", "id")),
        std::invalid_argument
    );
}

// Поиск несуществующего столбца
TEST(TableTests, FindNonexistentColumn)
{
    Table table("students");

    EXPECT_EQ(table.columnIndex("unknown"), -1);
}

// Добавление записи
TEST(TableTests, InsertRecord)
{
    Table table("students");

    table.addColumn(ColumnFactory::create("INT", "id"));
    table.addColumn(ColumnFactory::create("STRING", "name"));

    table.insert({1, std::string("Anna")});

    EXPECT_EQ(table.rowCount(), 1);
}

// Проверка количества значений
TEST(TableTests, InsertWrongNumberOfValuesThrows)
{
    Table table("students");

    table.addColumn(ColumnFactory::create("INT", "id"));
    table.addColumn(ColumnFactory::create("STRING", "name"));

    EXPECT_THROW(
        table.insert({1}),
        std::invalid_argument
    );
}

// Проверка типа значения
TEST(TableTests, InsertWrongTypeThrows)
{
    Table table("students");

    table.addColumn(ColumnFactory::create("INT", "id"));

    EXPECT_THROW(
        table.insert({std::string("hello")}),
        std::invalid_argument
    );
}

// Запрет добавления столбцов после вставки записей
TEST(TableTests, AddColumnAfterInsertThrows)
{
    Table table("students");

    table.addColumn(ColumnFactory::create("INT", "id"));
    table.insert({1});

    EXPECT_THROW(
        table.addColumn(ColumnFactory::create("STRING", "name")),
        std::invalid_argument
    );
}

// Выборка всех записей
TEST(TableTests, SelectAllRecords)
{
    Table table("students");

    table.addColumn(ColumnFactory::create("INT", "id"));
    table.addColumn(ColumnFactory::create("STRING", "name"));

    table.insert({1, std::string("Anna")});
    table.insert({2, std::string("Ivan")});

    const auto rows = table.select(nullptr);

    EXPECT_EQ(rows.size(), 2);
    EXPECT_EQ(table.rowCount(), 2);
}
