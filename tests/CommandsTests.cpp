#include <gtest/gtest.h>

#include "Database.hpp"
#include "Commands/Dispatcher.hpp"

#include <iostream>
#include <sstream>
#include <stdexcept>

// Перехватывает вывод в консоль
class CoutCapture {
private:
    std::ostringstream stream;
    std::streambuf* oldBuffer;

public:
    CoutCapture() {
        oldBuffer = std::cout.rdbuf(stream.rdbuf());
    }

    ~CoutCapture() {
        std::cout.rdbuf(oldBuffer);
    }

    std::string getOutput() const {
        return stream.str();
    }
};

// Вспомогательная функция для создания таблицы
void createStudentsTable(Database& db) {
    commands::dispatch(
        db,
        "CREATE TABLE students (id INT, name STRING, grade DOUBLE)"
    );
}

// CREATE TABLE

TEST(CommandTests, CreateTable) {
    Database db;

    commands::dispatch(
        db,
        "CREATE TABLE students (id INT, name STRING)"
    );

    EXPECT_EQ(db.get("students").name(), "students");
}

TEST(CommandTests, CreateTableCaseInsensitive) {
    Database db;

    commands::dispatch(
        db,
        "create table students (id INT)"
    );

    EXPECT_EQ(db.get("students").name(), "students");
}

TEST(CommandTests, CreateDuplicateTableThrows) {
    Database db;

    commands::dispatch(db, "CREATE TABLE students (id INT)");

    EXPECT_THROW(
        commands::dispatch(db, "CREATE TABLE students (id INT)"),
        std::exception
    );
}

TEST(CommandTests, CreateInvalidTableNameThrows) {
    Database db;

    EXPECT_THROW(
        commands::dispatch(db, "CREATE TABLE 123students (id INT)"),
        std::exception
    );
}

TEST(CommandTests, CreateInvalidColumnNameThrows) {
    Database db;

    EXPECT_THROW(
        commands::dispatch(db, "CREATE TABLE students (123id INT)"),
        std::exception
    );
}

TEST(CommandTests, CreateDuplicateColumnThrows) {
    Database db;

    EXPECT_THROW(
        commands::dispatch(
            db,
            "CREATE TABLE students (id INT, id STRING)"
        ),
        std::exception
    );
}

TEST(CommandTests, CreateUnknownColumnTypeThrows) {
    Database db;

    EXPECT_THROW(
        commands::dispatch(
            db,
            "CREATE TABLE students (id BOOLEAN)"
        ),
        std::exception
    );
}

TEST(CommandTests, CreateEmptyColumnListThrows) {
    Database db;

    EXPECT_THROW(
        commands::dispatch(db, "CREATE TABLE students ()"),
        std::exception
    );
}

TEST(CommandTests, CreateTableWithTrailingTextThrows) {
    Database db;

    EXPECT_THROW(
        commands::dispatch(
            db,
            "CREATE TABLE students (id INT) extra"
        ),
        std::exception
    );
}

TEST(CommandTests, CreateTableWithoutParenthesesThrows) {
    Database db;

    EXPECT_THROW(
        commands::dispatch(db, "CREATE TABLE students id INT"),
        std::exception
    );
}

// INSERT

TEST(CommandTests, InsertRow) {
    Database db;
    createStudentsTable(db);

    commands::dispatch(
        db,
        R"(INSERT INTO students VALUES (1, "Anna", 4.5))"
    );

    EXPECT_EQ(db.get("students").rowCount(), 1);
}

TEST(CommandTests, InsertMultipleRows) {
    Database db;
    createStudentsTable(db);

    commands::dispatch(
        db,
        R"(INSERT INTO students VALUES (1, "Anna", 4.5))"
    );

    commands::dispatch(
        db,
        R"(INSERT INTO students VALUES (2, "Ivan", 3.8))"
    );

    EXPECT_EQ(db.get("students").rowCount(), 2);
}

TEST(CommandTests, InsertStringWithComma) {
    Database db;

    commands::dispatch(
        db,
        "CREATE TABLE students (id INT, name STRING)"
    );

    commands::dispatch(
        db,
        R"(INSERT INTO students VALUES (1, "Anna, Smith"))"
    );

    EXPECT_EQ(db.get("students").rowCount(), 1);
}

TEST(CommandTests, InsertWrongNumberOfValuesThrows) {
    Database db;
    createStudentsTable(db);

    EXPECT_THROW(
        commands::dispatch(
            db,
            R"(INSERT INTO students VALUES (1, "Anna"))"
        ),
        std::exception
    );

    EXPECT_EQ(db.get("students").rowCount(), 0);
}

TEST(CommandTests, InsertWrongTypeThrows) {
    Database db;
    createStudentsTable(db);

    EXPECT_THROW(
        commands::dispatch(
            db,
            R"(INSERT INTO students VALUES ("one", "Anna", 4.5))"
        ),
        std::exception
    );

    EXPECT_EQ(db.get("students").rowCount(), 0);
}

TEST(CommandTests, InsertIntoNonexistentTableThrows) {
    Database db;

    EXPECT_THROW(
        commands::dispatch(
            db,
            R"(INSERT INTO students VALUES (1, "Anna", 4.5))"
        ),
        std::exception
    );
}

TEST(CommandTests, InsertWithoutParenthesesThrows) {
    Database db;
    createStudentsTable(db);

    EXPECT_THROW(
        commands::dispatch(
            db,
            R"(INSERT INTO students VALUES 1, "Anna", 4.5)"
        ),
        std::exception
    );
}

TEST(CommandTests, InsertEmptyValueThrows) {
    Database db;
    createStudentsTable(db);

    EXPECT_THROW(
        commands::dispatch(
            db,
            R"(INSERT INTO students VALUES (1, , 4.5))"
        ),
        std::exception
    );
}

TEST(CommandTests, InsertUnclosedQuotesThrows) {
    Database db;
    createStudentsTable(db);

    EXPECT_THROW(
        commands::dispatch(
            db,
            R"(INSERT INTO students VALUES (1, "Anna, 4.5))"
        ),
        std::exception
    );
}

// SELECT

TEST(CommandTests, SelectAllRows) {
    Database db;
    createStudentsTable(db);

    commands::dispatch(
        db,
        R"(INSERT INTO students VALUES (1, "Anna", 4.5))"
    );

    commands::dispatch(
        db,
        R"(INSERT INTO students VALUES (2, "Ivan", 3.8))"
    );

    CoutCapture capture;

    commands::dispatch(db, "SELECT * FROM students");

    std::string output = capture.getOutput();

    EXPECT_NE(output.find("Anna"), std::string::npos);
    EXPECT_NE(output.find("Ivan"), std::string::npos);
    EXPECT_NE(output.find("2 row(s) returned."), std::string::npos);
}

TEST(CommandTests, SelectWithWhere) {
    Database db;
    createStudentsTable(db);

    commands::dispatch(
        db,
        R"(INSERT INTO students VALUES (1, "Anna", 4.5))"
    );

    commands::dispatch(
        db,
        R"(INSERT INTO students VALUES (2, "Ivan", 3.8))"
    );

    CoutCapture capture;

    commands::dispatch(
        db,
        "SELECT * FROM students WHERE id = 1"
    );

    std::string output = capture.getOutput();

    EXPECT_NE(output.find("Anna"), std::string::npos);
    EXPECT_EQ(output.find("Ivan"), std::string::npos);
    EXPECT_NE(output.find("1 row(s) returned."), std::string::npos);
}

TEST(CommandTests, SelectWithNoMatchingRows) {
    Database db;
    createStudentsTable(db);

    commands::dispatch(
        db,
        R"(INSERT INTO students VALUES (1, "Anna", 4.5))"
    );

    CoutCapture capture;

    commands::dispatch(
        db,
        "SELECT * FROM students WHERE id = 100"
    );

    EXPECT_NE(
        capture.getOutput().find("0 row(s) returned."),
        std::string::npos
    );
}

TEST(CommandTests, SelectNonexistentTableThrows) {
    Database db;

    EXPECT_THROW(
        commands::dispatch(db, "SELECT * FROM students"),
        std::exception
    );
}

TEST(CommandTests, SelectUnknownColumnThrows) {
    Database db;
    createStudentsTable(db);

    EXPECT_THROW(
        commands::dispatch(
            db,
            "SELECT * FROM students WHERE age = 20"
        ),
        std::exception
    );
}

TEST(CommandTests, SelectUnknownOperatorThrows) {
    Database db;
    createStudentsTable(db);

    EXPECT_THROW(
        commands::dispatch(
            db,
            "SELECT * FROM students WHERE id == 1"
        ),
        std::exception
    );
}

TEST(CommandTests, SelectInvalidSyntaxThrows) {
    Database db;

    EXPECT_THROW(
        commands::dispatch(db, "SELECT students"),
        std::exception
    );
}

// DISPATCHER

TEST(CommandTests, EmptyCommandDoesNotThrow) {
    Database db;

    EXPECT_NO_THROW(commands::dispatch(db, ""));
}

TEST(CommandTests, ExitReturnsFalse) {
    Database db;

    EXPECT_FALSE(commands::dispatch(db, "EXIT"));
}

TEST(CommandTests, QuitReturnsFalse) {
    Database db;

    EXPECT_FALSE(commands::dispatch(db, "QUIT"));
}

TEST(CommandTests, UnknownCommandDoesNotThrow) {
    Database db;
    CoutCapture capture;

    EXPECT_NO_THROW(
        commands::dispatch(db, "SOMETHING")
    );

    EXPECT_NE(
        capture.getOutput().find("Unknown command"),
        std::string::npos
    );
}


// ==================== UPDATE TESTS ====================

TEST(UpdateTests, UpdateAllRows) {
    Database db;
    createStudentsTable(db);

    commands::dispatch(db, "INSERT INTO students VALUES (1, Anna, 4.0)");
    commands::dispatch(db, "INSERT INTO students VALUES (2, Bob, 3.0)");

    std::ostringstream output;
    auto* old = std::cout.rdbuf(output.rdbuf());

    commands::dispatch(db, "UPDATE students SET grade = 5.0");

    std::cout.rdbuf(old);

    EXPECT_NE(output.str().find("2 row(s) updated"), std::string::npos);
}

TEST(UpdateTests, UpdateWithWhere) {
    Database db;
    createStudentsTable(db);

    commands::dispatch(db, "INSERT INTO students VALUES (1, Anna, 4.0)");
    commands::dispatch(db, "INSERT INTO students VALUES (2, Bob, 3.0)");

    std::ostringstream output;
    auto* old = std::cout.rdbuf(output.rdbuf());

    commands::dispatch(db, "UPDATE students SET grade = 5.0 WHERE id = 1");

    std::cout.rdbuf(old);

    EXPECT_NE(output.str().find("1 row(s) updated"), std::string::npos);
}

TEST(UpdateTests, UpdateNoMatchingRows) {
    Database db;
    createStudentsTable(db);

    commands::dispatch(db, "INSERT INTO students VALUES (1, Anna, 4.0)");

    std::ostringstream output;
    auto* old = std::cout.rdbuf(output.rdbuf());

    commands::dispatch(db, "UPDATE students SET grade = 5.0 WHERE id = 100");

    std::cout.rdbuf(old);

    EXPECT_NE(output.str().find("0 row(s) updated"), std::string::npos);
}

TEST(UpdateTests, UpdateNonexistentTableThrows) {
    Database db;

    EXPECT_THROW(
        commands::dispatch(db, "UPDATE missing SET grade = 5.0"),
        std::invalid_argument
    );
}

TEST(UpdateTests, UpdateUnknownColumnThrows) {
    Database db;
    createStudentsTable(db);

    EXPECT_THROW(
        commands::dispatch(db, "UPDATE students SET age = 20"),
        std::invalid_argument
    );
}

TEST(UpdateTests, UpdateWrongValueTypeThrows) {
    Database db;
    createStudentsTable(db);

    EXPECT_THROW(
        commands::dispatch(db, "UPDATE students SET grade = Anna"),
        std::invalid_argument
    );
}

TEST(UpdateTests, UpdateUnknownConditionColumnThrows) {
    Database db;
    createStudentsTable(db);

    EXPECT_THROW(
        commands::dispatch(db, "UPDATE students SET grade = 5.0 WHERE age = 20"),
        std::invalid_argument
    );
}

TEST(UpdateTests, UpdateUnknownOperatorThrows) {
    Database db;
    createStudentsTable(db);

    EXPECT_THROW(
        commands::dispatch(db, "UPDATE students SET grade = 5.0 WHERE id == 1"),
        std::invalid_argument
    );
}

TEST(UpdateTests, UpdateInvalidSyntaxThrows) {
    Database db;
    createStudentsTable(db);

    EXPECT_THROW(
        commands::dispatch(db, "UPDATE students SET grade 5.0"),
        std::invalid_argument
    );
}

TEST(UpdateTests, UpdateMissingWhereThrows) {
    Database db;
    createStudentsTable(db);

    EXPECT_THROW(
        commands::dispatch(db, "UPDATE students SET grade = 5.0 WHERE"),
        std::invalid_argument
    );
}


// ==================== DELETE TESTS ====================

TEST(DeleteTests, DeleteAllRows) {
    Database db;
    createStudentsTable(db);

    commands::dispatch(db, "INSERT INTO students VALUES (1, Anna, 4.0)");
    commands::dispatch(db, "INSERT INTO students VALUES (2, Bob, 3.0)");

    std::ostringstream output;
    auto* old = std::cout.rdbuf(output.rdbuf());

    commands::dispatch(db, "DELETE FROM students");

    std::cout.rdbuf(old);

    EXPECT_EQ(db.get("students").rowCount(), 0);
    EXPECT_NE(output.str().find("2 row(s) deleted"), std::string::npos);
}

TEST(DeleteTests, DeleteWithWhere) {
    Database db;
    createStudentsTable(db);

    commands::dispatch(db, "INSERT INTO students VALUES (1, Anna, 4.0)");
    commands::dispatch(db, "INSERT INTO students VALUES (2, Bob, 3.0)");

    std::ostringstream output;
    auto* old = std::cout.rdbuf(output.rdbuf());

    commands::dispatch(db, "DELETE FROM students WHERE id = 1");

    std::cout.rdbuf(old);

    EXPECT_EQ(db.get("students").rowCount(), 1);
    EXPECT_NE(output.str().find("1 row(s) deleted"), std::string::npos);
}

TEST(DeleteTests, DeleteNoMatchingRows) {
    Database db;
    createStudentsTable(db);

    commands::dispatch(db, "INSERT INTO students VALUES (1, Anna, 4.0)");

    std::ostringstream output;
    auto* old = std::cout.rdbuf(output.rdbuf());

    commands::dispatch(db, "DELETE FROM students WHERE id = 100");

    std::cout.rdbuf(old);

    EXPECT_EQ(db.get("students").rowCount(), 1);
    EXPECT_NE(output.str().find("0 row(s) deleted"), std::string::npos);
}

TEST(DeleteTests, DeleteNonexistentTableThrows) {
    Database db;

    EXPECT_THROW(
        commands::dispatch(db, "DELETE FROM missing"),
        std::invalid_argument
    );
}

TEST(DeleteTests, DeleteUnknownColumnThrows) {
    Database db;
    createStudentsTable(db);

    EXPECT_THROW(
        commands::dispatch(db, "DELETE FROM students WHERE age = 20"),
        std::invalid_argument
    );
}

TEST(DeleteTests, DeleteUnknownOperatorThrows) {
    Database db;
    createStudentsTable(db);

    EXPECT_THROW(
        commands::dispatch(db, "DELETE FROM students WHERE id == 1"),
        std::invalid_argument
    );
}

TEST(DeleteTests, DeleteWrongSyntaxThrows) {
    Database db;
    createStudentsTable(db);

    EXPECT_THROW(
        commands::dispatch(db, "DELETE students"),
        std::invalid_argument
    );
}

TEST(DeleteTests, DeleteMissingWhereThrows) {
    Database db;
    createStudentsTable(db);

    EXPECT_THROW(
        commands::dispatch(db, "DELETE FROM students WHERE"),
        std::invalid_argument
    );
}
