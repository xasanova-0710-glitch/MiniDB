#pragma once

#include <string>
#include <vector>

class Database;

namespace commands {

void describeTable(Database& db, const std::vector<std::string>& tokens);

}