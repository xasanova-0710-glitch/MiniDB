
#include "Load.hpp"

#include "Database.hpp"

#include <iostream>
#include <stdexcept>

namespace commands {

void loadDatabase(Database& db, const std::vector<std::string>& tokens) {
    if (tokens.size() > 2) {
        throw std::invalid_argument("Syntax: LOAD [filename]");
    }

    const std::string filename =
        tokens.size() == 1 ? "db.txt" : tokens[1];

    db.load(filename);

    std::cout << "Loaded from " << filename << '\n';
}

}
