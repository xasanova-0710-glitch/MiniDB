
#include "CreateTable.hpp"
#include "Column.hpp"
#include "Database.hpp"
#include "Parser.hpp"

#include <cctype>
#include <sstream>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

namespace commands {

bool isValidIdentifier(const std::string& name) {
    if (name.empty()) {
        return false;
    }

    unsigned char first = static_cast<unsigned char>(name[0]);

    if (!std::isalpha(first) && name[0] != '_') {
        return false;
    }

    for (char c : name) {
        unsigned char ch = static_cast<unsigned char>(c);

        if (!std::isalnum(ch) && c != '_') {
            return false;
        }
    }

    return true;
}

void createTable(Database& db, const std::string& line,
                 const std::vector<std::string>& tokens) {

    if (tokens.size() < 4 ||
        upper(tokens[0]) != "CREATE" ||
        upper(tokens[1]) != "TABLE") {
        throw std::runtime_error(
            "Expected: CREATE TABLE name (col TYPE, ...)"
        );
    }

    const std::string tableName = tokens[2];

    if (!isValidIdentifier(tableName)) {
        throw std::runtime_error("Invalid table name: " + tableName);
    }

    const size_t open = line.find('(');
    const size_t close = line.rfind(')');

    if (open == std::string::npos ||
        close == std::string::npos ||
        open >= close) {
        throw std::runtime_error(
            "Expected: CREATE TABLE name (col TYPE, ...)"
        );
    }

    const std::string prefix = line.substr(0, open);
    std::istringstream prefixStream(prefix);

    std::string createKeyword;
    std::string tableKeyword;
    std::string parsedTableName;
    std::string extra;

    prefixStream >> createKeyword >> tableKeyword >> parsedTableName;

    if (upper(createKeyword) != "CREATE" ||
        upper(tableKeyword) != "TABLE" ||
        parsedTableName != tableName ||
        (prefixStream >> extra)) {
        throw std::runtime_error(
            "Expected: CREATE TABLE name (col TYPE, ...)"
        );
    }

    const std::string afterParenthesis = line.substr(close + 1);

    if (afterParenthesis.find_first_not_of(" \t\r\n") !=
        std::string::npos) {
        throw std::runtime_error(
            "Expected: CREATE TABLE name (col TYPE, ...)"
        );
    }

    const std::string body = line.substr(open + 1, close - open - 1);

    auto definitions = splitValues(body);

    if (definitions.empty()) {
        throw std::runtime_error("Table must contain at least one column");
    }

    std::vector<std::unique_ptr<Column>> columns;
    std::vector<std::string> columnNames;

    for (const auto& definition : definitions) {
        std::istringstream stream(definition);

        std::string columnName;
        std::string columnType;
        std::string extraToken;

        if (!(stream >> columnName >> columnType) || (stream >> extraToken)) {
            throw std::runtime_error("Invalid column definition: " + definition);
        }

        if (!isValidIdentifier(columnName)) {
            throw std::runtime_error("Invalid column name: " + columnName);
        }

        for (const auto& existingName : columnNames) {
            if (existingName == columnName) {
                throw std::runtime_error("Duplicate column: " + columnName);
            }
        }

        auto column = ColumnFactory::create(columnType, columnName);

        columnNames.push_back(columnName);
        columns.push_back(std::move(column));
    }

    db.createTable(tableName);

    Table& table = db.get(tableName);

    for (auto& column : columns) {
        table.addColumn(std::move(column));
    }
}

}
