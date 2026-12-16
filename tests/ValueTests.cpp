
#include <gtest/gtest.h>

#include <sstream>
#include <string>

#include "Value.hpp"

// Разбор целого числа
TEST(ValueTests, ParseInteger)
{
    Value value = parseValue("123");

    ASSERT_TRUE(std::holds_alternative<int>(value));
    EXPECT_EQ(std::get<int>(value), 123);
}

// Разбор вещественного числа
TEST(ValueTests, ParseDouble)
{
    Value value = parseValue("3.14");

    ASSERT_TRUE(std::holds_alternative<double>(value));
    EXPECT_DOUBLE_EQ(std::get<double>(value), 3.14);
}

// Разбор строки в кавычках
TEST(ValueTests, ParseQuotedString)
{
    Value value = parseValue("\"Hello World\"");

    ASSERT_TRUE(std::holds_alternative<std::string>(value));
    EXPECT_EQ(std::get<std::string>(value), "Hello World");
}

// Разбор обычного слова как строки
TEST(ValueTests, ParseUnquotedString)
{
    Value value = parseValue("Anna");

    ASSERT_TRUE(std::holds_alternative<std::string>(value));
    EXPECT_EQ(std::get<std::string>(value), "Anna");
}

// Проверка пустого значения
TEST(ValueTests, ParseEmptyValueThrows)
{
    EXPECT_THROW(parseValue(""), std::invalid_argument);
}

// Проверка некорректных кавычек
TEST(ValueTests, ParseInvalidQuotedStringThrows)
{
    EXPECT_THROW(
        parseValue("\"Hello"),
        std::invalid_argument
    );
}

// Проверка некорректного числа
TEST(ValueTests, ParseInvalidNumberThrows)
{
    EXPECT_THROW(
        parseValue("123abc"),
        std::invalid_argument
    );
}

// Преобразование целого числа в строку
TEST(ValueTests, ConvertIntegerToString)
{
    EXPECT_EQ(valueToString(Value{123}), "123");
}

// Преобразование вещественного числа в строку
TEST(ValueTests, ConvertDoubleToString)
{
    EXPECT_EQ(valueToString(Value{3.14}), "3.14");
}

// Преобразование строки в строку с кавычками
TEST(ValueTests, ConvertStringToQuotedString)
{
    EXPECT_EQ(
        valueToString(Value{std::string("Hello World")}, true),
        "\"Hello World\""
    );
}

// Запись и чтение целого числа
TEST(ValueTests, WriteAndReadInteger)
{
    std::stringstream stream;

    writeValue(stream, Value{123});

    Value result = readValue(stream);

    ASSERT_TRUE(std::holds_alternative<int>(result));
    EXPECT_EQ(std::get<int>(result), 123);
}

// Запись и чтение вещественного числа
TEST(ValueTests, WriteAndReadDouble)
{
    std::stringstream stream;

    writeValue(stream, Value{3.14});

    Value result = readValue(stream);

    ASSERT_TRUE(std::holds_alternative<double>(result));
    EXPECT_DOUBLE_EQ(std::get<double>(result), 3.14);
}

// Запись и чтение строки
TEST(ValueTests, WriteAndReadString)
{
    std::stringstream stream;

    writeValue(stream, Value{std::string("Hello World")});

    Value result = readValue(stream);

    ASSERT_TRUE(std::holds_alternative<std::string>(result));
    EXPECT_EQ(std::get<std::string>(result), "Hello World");
}

// Проверка неизвестного типа при чтении
TEST(ValueTests, ReadUnknownTypeThrows)
{
    std::stringstream stream("X 123");

    EXPECT_THROW(readValue(stream), std::runtime_error);
}
