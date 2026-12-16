#include "Help.hpp"

#include <iostream>
#include <stdexcept>

namespace commands {

void printHelp(const std::vector<std::string>& tokens) {
    if (tokens.size() != 1) {
        throw std::invalid_argument("Syntax: HELP");
    }

    std::cout
        << "CREATE TABLE name (col TYPE, ...)\n"
        << "DROP TABLE name\n"
        << "INSERT INTO name VALUES (v1, v2, ...)\n"
        << "SELECT * FROM name [WHERE col op value]\n"
        << "UPDATE name SET col = value [WHERE col op value]\n"
        << "DELETE FROM name [WHERE col op value]\n"
        << "TABLES | DESCRIBE name | SAVE | LOAD | EXIT\n";
}

}