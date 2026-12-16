
#include <gtest/gtest.h>

#include "Database.hpp"
#include "Column.hpp"
#include "Commands/Dispatcher.hpp"

#include <filesystem>
#include <fstream>
#include <iostream>
#include <memory>
#include <sstream>
#include <string>
#include <vector>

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

class TemporaryFile {
public:
    explicit TemporaryFile(const std::string& name)
        : path_(std::filesystem::temp_directory_path() / name) {
        std::filesystem::remove(path_);
    }

    ~TemporaryFile() {
        std::error_code error;
        std::filesystem::remove(path_, error);
    }

    const std::string path() const {
        return path_.string();
    }

    void write(const std::string& content) {
        std::ofstream file(path_);
        file << content;
    }

private:
    std::filesystem::path path_;
};

void createPeopleTable(Database& db) {
    db.createTable("people");

    auto& table = db.get("people");

    table.addColumn(ColumnFactory::create("INT", "id"));
    table.addColumn(ColumnFactory::create("STRING", "name"));
    table.addColumn(ColumnFactory::create("DOUBLE", "grade"));
}

void fillPeopleTable(Database& db) {
    createPeopleTable(db);

    db.get("people").insert({
        1,
        std::string("Anna"),
        4.5
    });

    db.get("people").insert({
        2,
        std::string("Ivan"),
        3.8
    });
}

} // namespace

// SAVE / LOAD DATABASE

TEST(SaveLoadTests, SaveAndLoadDatabase) {
    TemporaryFile file("minidb_roundtrip.txt");

    Database original;
    fillPeopleTable(original);

    original.save(file.path());

    Database loaded;
    loaded.load(file.path());

    EXPECT_EQ(loaded.get("people").rowCount(), 2);
    EXPECT_EQ(loaded.get("people").columns().size(), 3);
}

TEST(SaveLoadTests, SaveAndLoadMultipleTables) {
    TemporaryFile file("minidb_multiple_tables.txt");

    Database original;
    fillPeopleTable(original);

    original.createTable("numbers");
    original.get("numbers").addColumn(
        ColumnFactory::create("INT", "value")
    );
    original.get("numbers").insert({10});

    original.save(file.path());

    Database loaded;
    loaded.load(file.path());

    EXPECT_EQ(loaded.get("people").rowCount(), 2);
    EXPECT_EQ(loaded.get("numbers").rowCount(), 1);
}

TEST(SaveLoadTests, SaveAndLoadEmptyTable) {
    TemporaryFile file("minidb_empty_table.txt");

    Database original;
    createPeopleTable(original);

    original.save(file.path());

    Database loaded;
    loaded.load(file.path());

    EXPECT_EQ(loaded.get("people").rowCount(), 0);
}

TEST(SaveLoadTests, SaveAndLoadStringWithSpaces) {
    TemporaryFile file("minidb_spaces.txt");

    Database original;
    original.createTable("people");

    original.get("people").addColumn(
        ColumnFactory::create("STRING", "name")
    );

    original.get("people").insert({
        std::string("Anna Smith")
    });

    original.save(file.path());

    Database loaded;
    loaded.load(file.path());

    auto rows = loaded.get("people").select(nullptr);

    ASSERT_EQ(rows.size(), 1);
    EXPECT_EQ(
        std::get<std::string>(rows[0].values()[0]),
        "Anna Smith"
    );
}

TEST(SaveLoadTests, SaveAndLoadStringWithComma) {
    TemporaryFile file("minidb_comma.txt");

    Database original;
    original.createTable("people");

    original.get("people").addColumn(
        ColumnFactory::create("STRING", "name")
    );

    original.get("people").insert({
        std::string("Smith, Anna")
    });

    original.save(file.path());

    Database loaded;
    loaded.load(file.path());

    auto rows = loaded.get("people").select(nullptr);

    ASSERT_EQ(rows.size(), 1);
    EXPECT_EQ(
        std::get<std::string>(rows[0].values()[0]),
        "Smith, Anna"
    );
}

TEST(SaveLoadTests, SaveAndLoadStringWithQuotes) {
    TemporaryFile file("minidb_quotes.txt");

    Database original;
    original.createTable("people");

    original.get("people").addColumn(
        ColumnFactory::create("STRING", "name")
    );

    original.get("people").insert({
        std::string("Anna \"Smith\"")
    });

    original.save(file.path());

    Database loaded;
    loaded.load(file.path());

    auto rows = loaded.get("people").select(nullptr);

    ASSERT_EQ(rows.size(), 1);
    EXPECT_EQ(
        std::get<std::string>(rows[0].values()[0]),
        "Anna \"Smith\""
    );
}

TEST(SaveLoadTests, LoadReplacesExistingDatabase) {
    TemporaryFile file("minidb_replace.txt");

    Database original;
    fillPeopleTable(original);
    original.save(file.path());

    Database loaded;
    loaded.createTable("old_table");

    loaded.load(file.path());

    EXPECT_THROW(loaded.get("old_table"), std::invalid_argument);
    EXPECT_EQ(loaded.get("people").rowCount(), 2);
}

TEST(SaveLoadTests, LoadNonexistentFileThrows) {
    Database db;

    EXPECT_THROW(
        db.load("minidb_file_that_does_not_exist.txt"),
        std::runtime_error
    );
}

TEST(SaveLoadTests, LoadEmptyFileThrows) {
    TemporaryFile file("minidb_empty.txt");
    file.write("");

    Database db;

    EXPECT_THROW(
        db.load(file.path()),
        std::runtime_error
    );
}

TEST(SaveLoadTests, LoadUnknownEntryThrows) {
    TemporaryFile file("minidb_unknown_entry.txt");
    file.write("UNKNOWN something\n");

    Database db;

    EXPECT_THROW(
        db.load(file.path()),
        std::exception
    );
}

TEST(SaveLoadTests, LoadColumnBeforeTableThrows) {
    TemporaryFile file("minidb_column_before_table.txt");
    file.write("COLUMN \"id\" INT\n");

    Database db;

    EXPECT_THROW(
        db.load(file.path()),
        std::exception
    );
}

TEST(SaveLoadTests, LoadRowBeforeTableThrows) {
    TemporaryFile file("minidb_row_before_table.txt");
    file.write("ROW I 1\n");

    Database db;

    EXPECT_THROW(
        db.load(file.path()),
        std::exception
    );
}

TEST(SaveLoadTests, LoadUnknownColumnTypeThrows) {
    TemporaryFile file("minidb_unknown_type.txt");
    file.write(
        "TABLE \"people\"\n"
        "COLUMN \"id\" UNKNOWN\n"
    );

    Database db;

    EXPECT_THROW(
        db.load(file.path()),
        std::exception
    );
}

TEST(SaveLoadTests, LoadDuplicateTableThrows) {
    TemporaryFile file("minidb_duplicate_table.txt");
    file.write(
        "TABLE \"people\"\n"
        "TABLE \"people\"\n"
    );

    Database db;

    EXPECT_THROW(
        db.load(file.path()),
        std::exception
    );
}

TEST(SaveLoadTests, LoadDuplicateColumnThrows) {
    TemporaryFile file("minidb_duplicate_column.txt");
    file.write(
        "TABLE \"people\"\n"
        "COLUMN \"id\" INT\n"
        "COLUMN \"id\" INT\n"
    );

    Database db;

    EXPECT_THROW(
        db.load(file.path()),
        std::exception
    );
}

TEST(SaveLoadTests, LoadWrongNumberOfValuesThrows) {
    TemporaryFile file("minidb_wrong_count.txt");
    file.write(
        "TABLE \"people\"\n"
        "COLUMN \"id\" INT\n"
        "COLUMN \"name\" STRING\n"
        "ROW I 1\n"
    );

    Database db;

    EXPECT_THROW(
        db.load(file.path()),
        std::exception
    );
}

TEST(SaveLoadTests, LoadWrongValueTypeThrows) {
    TemporaryFile file("minidb_wrong_type.txt");
    file.write(
        "TABLE \"people\"\n"
        "COLUMN \"id\" INT\n"
        "ROW S \"text\"\n"
    );

    Database db;

    EXPECT_THROW(
        db.load(file.path()),
        std::exception
    );
}

TEST(SaveLoadTests, LoadMalformedTableEntryThrows) {
    TemporaryFile file("minidb_bad_table.txt");
    file.write("TABLE\n");

    Database db;

    EXPECT_THROW(
        db.load(file.path()),
        std::exception
    );
}

TEST(SaveLoadTests, LoadMalformedColumnEntryThrows) {
    TemporaryFile file("minidb_bad_column.txt");
    file.write(
        "TABLE \"people\"\n"
        "COLUMN\n"
    );

    Database db;

    EXPECT_THROW(
        db.load(file.path()),
        std::exception
    );
}

TEST(SaveLoadTests, LoadUnknownValueTagThrows) {
    TemporaryFile file("minidb_bad_value_tag.txt");
    file.write(
        "TABLE \"people\"\n"
        "COLUMN \"id\" INT\n"
        "ROW X 1\n"
    );

    Database db;

    EXPECT_THROW(
        db.load(file.path()),
        std::exception
    );
}

TEST(SaveLoadTests, FailedLoadDoesNotChangeExistingDatabase) {
    TemporaryFile file("minidb_atomic_load.txt");
    file.write(
        "TABLE \"new_table\"\n"
        "COLUMN \"id\" INT\n"
        "ROW S \"wrong type\"\n"
    );

    Database db;
    db.createTable("old_table");

    db.get("old_table").addColumn(
        ColumnFactory::create("INT", "id")
    );

    db.get("old_table").insert({42});

    EXPECT_THROW(
        db.load(file.path()),
        std::exception
    );

    EXPECT_EQ(db.get("old_table").rowCount(), 1);
    EXPECT_EQ(
        std::get<int>(
            db.get("old_table").select(nullptr)[0].values()[0]
        ),
        42
    );

    EXPECT_THROW(
        db.get("new_table"),
        std::invalid_argument
    );
}

// SAVE / LOAD COMMANDS

TEST(SaveLoadCommandTests, SaveWithArgumentsThrows) {
    Database db;

    EXPECT_THROW(
        commands::dispatch(db, "SAVE test.txt"),
        std::invalid_argument
    );
}

TEST(SaveLoadCommandTests, LoadWithTooManyArgumentsThrows) {
    Database db;

    EXPECT_THROW(
        commands::dispatch(db, "LOAD file1.txt file2.txt"),
        std::invalid_argument
    );
}

TEST(SaveLoadCommandTests, LoadWithFilename) {
    TemporaryFile file("minidb_command_load.txt");

    file.write(
        "TABLE \"people\"\n"
        "COLUMN \"id\" INT\n"
        "ROW I 10\n"
    );

    Database db;
    CoutCapture capture;

    commands::dispatch(db, "LOAD " + file.path());

    EXPECT_EQ(db.get("people").rowCount(), 1);
    EXPECT_NE(
        capture.str().find("Loaded from"),
        std::string::npos
    );
}

TEST(SaveLoadCommandTests, LoadWithoutFilenameUsesDefaultFile) {
    TemporaryFile file("db.txt");

    file.write(
        "TABLE \"people\"\n"
        "COLUMN \"id\" INT\n"
        "ROW I 10\n"
    );

    Database db;
    CoutCapture capture;

    EXPECT_NO_THROW(db.load(file.path()));
    EXPECT_EQ(db.get("people").rowCount(), 1);
}
