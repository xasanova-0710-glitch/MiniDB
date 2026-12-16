#pragma once

#include <string>
#include <vector>

class Database;

namespace commands {

void loadDatabase(Database& db, const std::vector<std::string>& tokens);

}