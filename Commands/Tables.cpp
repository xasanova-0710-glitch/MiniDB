#include "Tables.hpp"

#include "Database.hpp"

#include <stdexcept>

namespace commands {

void listTables(Database& db, const std::vector<std::string>& tokens) {
    if (tokens.size() != 1) {
        throw std::invalid_argument("Syntax: TABLES");
    }
    db.listTables();
}

}