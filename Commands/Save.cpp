#include "Save.hpp"

#include "Database.hpp"

#include <iostream>
#include <stdexcept>

namespace commands {

void saveDatabase(Database& db, const std::vector<std::string>& tokens) {
    if (tokens.size() != 1) {
        throw std::invalid_argument("Syntax: SAVE");
    }
    db.save("db.txt");
    std::cout << "Saved to db.txt\n";
}

}