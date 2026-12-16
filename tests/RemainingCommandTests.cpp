
#include <gtest/gtest.h>

#include "Database.hpp"
#include "Commands/Dispatcher.hpp"

#include <iostream>
#include <sstream>
#include <string>

namespace {

class CoutCapture {
public:
    CoutCapture() : old_(std::cout.rdbuf(buffer_.rdbuf())) {}

    ~CoutCapture() {
        std::cout.rdbuf(old_);
    }

    std::string str() const {
        return buffer_.str();
    }

private:
    std::ostringstream buffer_;
    std::streambuf* old_;
};

void createTestTable(Database& db) {
    db.createTable("students");

    auto& table = db.get("students");

    table.addColumn(ColumnFactory::create("INT", "id"));
    table.addColumn(ColumnFactory::create("STRING", "name"));
    table.addColumn(ColumnFactory::create("DOUBLE", "grade"));

    table.insert({1, std::string("Anna"), 4.5});
}

} // namespace

// DROP TABLE

TEST(RemainingCommandTests, DropTable) {
    Database db;
    createTestTable(db);

    CoutCapture capture;

    EXPECT_NO_THROW(
        commands::dispatch(db, "DROP TABLE students")
    );

    EXPECT_THROW(
        db.get("students"),
        std::invalid_argument
    );

    EXPECT_NE(
        capture.str().find("Table dropped."),
        std::string::npos
    );
}

TEST(RemainingCommandTests, DropNonexistentTableThrows) {
    Database db;

    EXPECT_THROW(
        commands::dispatch(db, "DROP TABLE missing"),
        std::invalid_argument
    );
}

TEST(RemainingCommandTests, DropTableInvalidSyntaxThrows) {
    Database db;
    createTestTable(db);

    EXPECT_THROW(
        commands::dispatch(db, "DROP TABLE"),
        std::invalid_argument
    );

    EXPECT_THROW(
        commands::dispatch(db, "DROP TABLE students extra"),
        std::invalid_argument
    );
}

// DESCRIBE

TEST(RemainingCommandTests, DescribeTable) {
    Database db;
    createTestTable(db);

    CoutCapture capture;

    EXPECT_NO_THROW(
        commands::dispatch(db, "DESCRIBE students")
    );

    const std::string output = capture.str();

    EXPECT_NE(output.find("id"), std::string::npos);
    EXPECT_NE(output.find("name"), std::string::npos);
    EXPECT_NE(output.find("grade"), std::string::npos);
}

TEST(RemainingCommandTests, DescribeEmptyTable) {
    Database db;
    db.createTable("empty");

    CoutCapture capture;

    EXPECT_NO_THROW(
        commands::dispatch(db, "DESCRIBE empty")
    );
}

TEST(RemainingCommandTests, DescribeNonexistentTableThrows) {
    Database db;

    EXPECT_THROW(
        commands::dispatch(db, "DESCRIBE missing"),
        std::invalid_argument
    );
}

TEST(RemainingCommandTests, DescribeInvalidSyntaxThrows) {
    Database db;

    EXPECT_THROW(
        commands::dispatch(db, "DESCRIBE"),
        std::invalid_argument
    );

    EXPECT_THROW(
        commands::dispatch(db, "DESCRIBE students extra"),
        std::invalid_argument
    );
}

// TABLES

TEST(RemainingCommandTests, TablesListsAllTables) {
    Database db;

    db.createTable("students");
    db.createTable("teachers");
    db.createTable("courses");

    CoutCapture capture;

    EXPECT_NO_THROW(
        commands::dispatch(db, "TABLES")
    );

    const std::string output = capture.str();

    EXPECT_NE(output.find("students"), std::string::npos);
    EXPECT_NE(output.find("teachers"), std::string::npos);
    EXPECT_NE(output.find("courses"), std::string::npos);
}

TEST(RemainingCommandTests, TablesWithEmptyDatabase) {
    Database db;

    CoutCapture capture;

    EXPECT_NO_THROW(
        commands::dispatch(db, "TABLES")
    );

    EXPECT_TRUE(capture.str().empty());
}

TEST(RemainingCommandTests, TablesInvalidSyntaxThrows) {
    Database db;

    EXPECT_THROW(
        commands::dispatch(db, "TABLES extra"),
        std::invalid_argument
    );
}

// HELP

TEST(RemainingCommandTests, HelpPrintsCommands) {
    Database db;

    CoutCapture capture;

    EXPECT_NO_THROW(
        commands::dispatch(db, "HELP")
    );

    const std::string output = capture.str();

    EXPECT_NE(output.find("CREATE TABLE"), std::string::npos);
    EXPECT_NE(output.find("DROP TABLE"), std::string::npos);
    EXPECT_NE(output.find("INSERT INTO"), std::string::npos);
    EXPECT_NE(output.find("SELECT"), std::string::npos);
    EXPECT_NE(output.find("UPDATE"), std::string::npos);
    EXPECT_NE(output.find("DELETE"), std::string::npos);
    EXPECT_NE(output.find("TABLES"), std::string::npos);
    EXPECT_NE(output.find("DESCRIBE"), std::string::npos);
    EXPECT_NE(output.find("SAVE"), std::string::npos);
    EXPECT_NE(output.find("LOAD"), std::string::npos);
    EXPECT_NE(output.find("EXIT"), std::string::npos);
}

TEST(RemainingCommandTests, HelpInvalidSyntaxThrows) {
    Database db;

    EXPECT_THROW(
        commands::dispatch(db, "HELP extra"),
        std::invalid_argument
    );
}
