#include "DropTable.hpp"

#include "Database.hpp"

#include <iostream>
#include <stdexcept>

namespace commands {

void dropTable(Database& db, const std::vector<std::string>& tokens) {
    if (tokens.size() != 3) {
        throw std::invalid_argument("Syntax: DROP TABLE name");
    }

    db.dropTable(tokens[2]);
    std::cout << "Table dropped.\n";
}

}