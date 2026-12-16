#include "Select.hpp"

#include "Condition.hpp"
#include "Database.hpp"
#include "Parser.hpp"

#include <iostream>
#include <memory>
#include <stdexcept>

namespace commands {

void selectRows(Database& db, const std::vector<std::string>& tokens) {
    if (tokens.size() != 4 && tokens.size() != 8) {
        throw std::invalid_argument(
            "Syntax: SELECT * FROM table [WHERE col op value]");
    }
    if (upper(tokens[1]) != "*" || upper(tokens[2]) != "FROM") {
        throw std::invalid_argument("Expected: SELECT * FROM table");
    }

    auto& table = db.get(tokens[3]);

    std::unique_ptr<Condition> condition;
    if (tokens.size() == 8) {
        if (upper(tokens[4]) != "WHERE") {
            throw std::invalid_argument("Expected WHERE");
        }
        condition = ConditionFactory::create(
            tokens[6], tokens[5], parseValue(tokens[7]));
    }

    auto rows = table.select(condition.get());
    table.print(rows);
    std::cout << rows.size() << " row(s) returned.\n";
}

}