
#include <gtest/gtest.h>

#include "Condition.hpp"
#include "Table.hpp"

// Проверка оператора =
TEST(ConditionTests, Equals)
{
    Table table("students");
    table.addColumn(ColumnFactory::create("INT", "id"));

    table.insert({1});
    table.insert({2});
    table.insert({3});

    auto condition = ConditionFactory::create("=", "id", 2);

    EXPECT_EQ(table.select(condition.get()).size(), 1);
}

// Проверка оператора !=
TEST(ConditionTests, NotEquals)
{
    Table table("students");
    table.addColumn(ColumnFactory::create("INT", "id"));

    table.insert({1});
    table.insert({2});
    table.insert({3});

    auto condition = ConditionFactory::create("!=", "id", 2);

    EXPECT_EQ(table.select(condition.get()).size(), 2);
}

// Проверка оператора >
TEST(ConditionTests, Greater)
{
    Table table("students");
    table.addColumn(ColumnFactory::create("INT", "id"));

    table.insert({1});
    table.insert({2});
    table.insert({3});

    auto condition = ConditionFactory::create(">", "id", 2);

    EXPECT_EQ(table.select(condition.get()).size(), 1);
}

// Проверка оператора <
TEST(ConditionTests, Less)
{
    Table table("students");
    table.addColumn(ColumnFactory::create("INT", "id"));

    table.insert({1});
    table.insert({2});
    table.insert({3});

    auto condition = ConditionFactory::create("<", "id", 2);

    EXPECT_EQ(table.select(condition.get()).size(), 1);
}

// Проверка оператора >=
TEST(ConditionTests, GreaterEqual)
{
    Table table("students");
    table.addColumn(ColumnFactory::create("INT", "id"));

    table.insert({1});
    table.insert({2});
    table.insert({3});

    auto condition = ConditionFactory::create(">=", "id", 2);

    EXPECT_EQ(table.select(condition.get()).size(), 2);
}

// Проверка оператора <=
TEST(ConditionTests, LessEqual)
{
    Table table("students");
    table.addColumn(ColumnFactory::create("INT", "id"));

    table.insert({1});
    table.insert({2});
    table.insert({3});

    auto condition = ConditionFactory::create("<=", "id", 2);

    EXPECT_EQ(table.select(condition.get()).size(), 2);
}

// Проверка сравнения int и double
TEST(ConditionTests, CompareIntAndDouble)
{
    EXPECT_TRUE(valuesEqual(Value{5}, Value{5.0}));
    EXPECT_TRUE(valuesGreater(Value{6}, Value{5.5}));
    EXPECT_TRUE(valuesLess(Value{4}, Value{4.5}));
}

// Проверка лексикографического сравнения строк
TEST(ConditionTests, CompareStringsLexicographically)
{
    EXPECT_TRUE(valuesLess(
        Value{std::string("Anna")},
        Value{std::string("Ivan")}
    ));

    EXPECT_TRUE(valuesGreater(
        Value{std::string("Zoe")},
        Value{std::string("Anna")}
    ));

    EXPECT_FALSE(valuesEqual(
        Value{std::string("Anna")},
        Value{std::string("Ivan")}
    ));
}

// Проверка несовместимых типов
TEST(ConditionTests, DifferentTypesAreNotEqual)
{
    EXPECT_FALSE(valuesEqual(
        Value{10},
        Value{std::string("10")}
    ));

    EXPECT_FALSE(valuesGreater(
        Value{10},
        Value{std::string("5")}
    ));

    EXPECT_FALSE(valuesLess(
        Value{std::string("5")},
        Value{10}
    ));
}

// Проверка неизвестного оператора
TEST(ConditionTests, UnknownOperatorThrows)
{
    EXPECT_THROW(
        ConditionFactory::create("LIKE", "name", std::string("Anna")),
        std::invalid_argument
    );
}

// Проверка имени и значения условия
TEST(ConditionTests, ConditionStoresColumnAndValue)
{
    auto condition = ConditionFactory::create(
        "=", "id", 10
    );

    EXPECT_EQ(condition->column(), "id");
    EXPECT_EQ(std::get<int>(condition->value()), 10);
}
