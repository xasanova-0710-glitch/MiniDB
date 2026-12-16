
#include <gtest/gtest.h>
#include "Parser.hpp"

// tokenize

TEST(ParserTests, TokenizeSimpleCommand) {
    auto tokens = tokenize("CREATE TABLE students");

    ASSERT_EQ(tokens.size(), 3);
    EXPECT_EQ(tokens[0], "CREATE");
    EXPECT_EQ(tokens[1], "TABLE");
    EXPECT_EQ(tokens[2], "students");
}

TEST(ParserTests, TokenizeMultipleSpaces) {
    auto tokens = tokenize("CREATE   TABLE    students");

    ASSERT_EQ(tokens.size(), 3);
    EXPECT_EQ(tokens[0], "CREATE");
    EXPECT_EQ(tokens[1], "TABLE");
    EXPECT_EQ(tokens[2], "students");
}

TEST(ParserTests, TokenizeQuotedString) {
    auto tokens = tokenize(R"(INSERT INTO students VALUES "Anna Smith")");

    ASSERT_EQ(tokens.size(), 5);
    EXPECT_EQ(tokens[4], R"("Anna Smith")");
}

TEST(ParserTests, TokenizeEmptyString) {
    auto tokens = tokenize("");

    EXPECT_TRUE(tokens.empty());
}

TEST(ParserTests, TokenizeUnclosedQuotesThrows) {
    EXPECT_THROW(tokenize(R"(INSERT INTO students VALUES "Anna)"),
                 std::invalid_argument);
}

TEST(ParserTests, TokenizeEscapedQuote) {
    auto tokens = tokenize(R"(INSERT INTO students VALUES "Anna \"Smith\"")");

    ASSERT_EQ(tokens.size(), 5);
    EXPECT_EQ(tokens[4], R"("Anna \"Smith\"")");
}

TEST(ParserTests, TokenizeTabs) {
    auto tokens = tokenize("CREATE\tTABLE\tstudents");

    ASSERT_EQ(tokens.size(), 3);
    EXPECT_EQ(tokens[0], "CREATE");
    EXPECT_EQ(tokens[1], "TABLE");
    EXPECT_EQ(tokens[2], "students");
}

// splitValues

TEST(ParserTests, SplitSimpleValues) {
    auto values = splitValues("1, 2, 3");

    ASSERT_EQ(values.size(), 3);
    EXPECT_EQ(values[0], "1");
    EXPECT_EQ(values[1], "2");
    EXPECT_EQ(values[2], "3");
}

TEST(ParserTests, SplitQuotedStringWithComma) {
    auto values = splitValues(R"(1, "Anna, Smith", 3)");

    ASSERT_EQ(values.size(), 3);
    EXPECT_EQ(values[0], "1");
    EXPECT_EQ(values[1], R"("Anna, Smith")");
    EXPECT_EQ(values[2], "3");
}

TEST(ParserTests, SplitSingleValue) {
    auto values = splitValues("123");

    ASSERT_EQ(values.size(), 1);
    EXPECT_EQ(values[0], "123");
}

TEST(ParserTests, SplitEmptyString) {
    auto values = splitValues("");

    EXPECT_TRUE(values.empty());
}

TEST(ParserTests, SplitValuesWithExtraSpaces) {
    auto values = splitValues(" 1 ,  2 , 3 ");

    ASSERT_EQ(values.size(), 3);
    EXPECT_EQ(values[0], "1");
    EXPECT_EQ(values[1], "2");
    EXPECT_EQ(values[2], "3");
}

TEST(ParserTests, SplitEmptyValueInMiddleThrows) {
    EXPECT_THROW(splitValues("1, , 3"), std::invalid_argument);
}

TEST(ParserTests, SplitEmptyValueAtBeginningThrows) {
    EXPECT_THROW(splitValues(", 1, 2"), std::invalid_argument);
}

TEST(ParserTests, SplitEmptyValueAtEndThrows) {
    EXPECT_THROW(splitValues("1, 2,"), std::invalid_argument);
}

TEST(ParserTests, SplitUnclosedQuotesThrows) {
    EXPECT_THROW(splitValues(R"(1, "Anna, Smith)"),
                 std::invalid_argument);
}

TEST(ParserTests, SplitEscapedQuote) {
    auto values = splitValues(R"("Anna \"Smith\"", 25)");

    ASSERT_EQ(values.size(), 2);
    EXPECT_EQ(values[0], R"("Anna \"Smith\"")");
    EXPECT_EQ(values[1], "25");
}

// upper

TEST(ParserTests, UpperLowercaseString) {
    EXPECT_EQ(upper("hello"), "HELLO");
}

TEST(ParserTests, UpperMixedCaseString) {
    EXPECT_EQ(upper("CrEaTe TaBlE"), "CREATE TABLE");
}

TEST(ParserTests, UpperAlreadyUppercase) {
    EXPECT_EQ(upper("SELECT"), "SELECT");
}

TEST(ParserTests, UpperEmptyString) {
    EXPECT_EQ(upper(""), "");
}

TEST(ParserTests, UpperDoesNotChangeNumbers) {
    EXPECT_EQ(upper("student123"), "STUDENT123");
}
