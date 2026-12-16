#pragma once

#include <string>
#include <vector>

class Database;

namespace commands {

void createTable(Database& db,
                 const std::string& line,
                 const std::vector<std::string>& tokens);

}