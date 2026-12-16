#include "Delete.hpp"

#include "Condition.hpp"
#include "Database.hpp"
#include "Parser.hpp"

#include <iostream>
#include <memory>
#include <stdexcept>

namespace commands {

void deleteRows(Database& db, const std::vector<std::string>& tokens) {
    if (tokens.size() != 3 && tokens.size() != 7) {
        throw std::invalid_argument(
            "Syntax: DELETE FROM table [WHERE col op value]");
    }
    if (upper(tokens[1]) != "FROM") {
        throw std::invalid_argument("Expected FROM");
    }

    auto& table = db.get(tokens[2]);

    std::unique_ptr<Condition> condition;
    if (tokens.size() == 7) {
        if (upper(tokens[3]) != "WHERE") {
            throw std::invalid_argument("Expected WHERE");
        }
        condition = ConditionFactory::create(
            tokens[5], tokens[4], parseValue(tokens[6]));
    }

    const int count = table.erase(condition.get());
    std::cout << count << " row(s) deleted.\n";
}

}