#include "Update.hpp"

#include "Condition.hpp"
#include "Database.hpp"
#include "Parser.hpp"

#include <iostream>
#include <memory>
#include <stdexcept>

namespace commands {

void updateRows(Database& db, const std::vector<std::string>& tokens) {
    if (tokens.size() != 6 && tokens.size() != 10) {
        throw std::invalid_argument(
            "Syntax: UPDATE table SET col = value [WHERE col op value]");
    }

    auto& table = db.get(tokens[1]);
    if (upper(tokens[2]) != "SET") {
        throw std::invalid_argument("Expected SET");
    }
    if (tokens[4] != "=") {
        throw std::invalid_argument("Expected =");
    }

    const std::string column = tokens[3];
    Value newValue = parseValue(tokens[5]);

    std::unique_ptr<Condition> condition;
    if (tokens.size() == 10) {
        if (upper(tokens[6]) != "WHERE") {
            throw std::invalid_argument("Expected WHERE");
        }
        condition = ConditionFactory::create(
            tokens[8], tokens[7], parseValue(tokens[9]));
    }

    const int count = table.update(column, newValue, condition.get());
    std::cout << count << " row(s) updated.\n";
}

}