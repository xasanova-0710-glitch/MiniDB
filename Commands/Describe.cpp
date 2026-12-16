#include "Describe.hpp"

#include "Database.hpp"

#include <stdexcept>

namespace commands {

void describeTable(Database& db, const std::vector<std::string>& tokens) {
    if (tokens.size() != 2) {
        throw std::invalid_argument("Syntax: DESCRIBE name");
    }
    db.get(tokens[1]).describe();
}

}