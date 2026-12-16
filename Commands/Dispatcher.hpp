#pragma once

#include <string>

class Database;

namespace commands {

// Возвращает false, если команда инициирует выход (EXIT/QUIT).
bool dispatch(Database& db, const std::string& line);

}