#pragma once

#include <string>
#include <vector>

class Database;

namespace commands {

void selectRows(Database& db, const std::vector<std::string>& tokens);

}