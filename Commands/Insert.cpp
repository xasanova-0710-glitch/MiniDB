#include "Insert.hpp"

#include "Database.hpp"
#include "Parser.hpp"

#include <iostream>
#include <stdexcept>

namespace commands {

void insertInto(Database& db,
                const std::string& line,
                const std::vector<std::string>& tokens) {
    if (tokens.size() < 4 || upper(tokens[3]) != "VALUES") {
        throw std::invalid_argument(
            "Expected: INSERT INTO name VALUES (...)");
    }

    auto& table = db.get(tokens[2]);

    const size_t open = line.find('(');
    const size_t close = line.rfind(')');
    if (open == std::string::npos ||
        close == std::string::npos ||
        close <= open) {
        throw std::invalid_argument(
            "Expected: INSERT INTO name VALUES (...)");
    }

    const std::string body = line.substr(open + 1, close - open - 1);
    auto parts = splitValues(body);

    std::vector<Value> values;
    values.reserve(parts.size());
    for (const auto& part : parts) {
        values.push_back(parseValue(part));
    }

    table.insert(values);
    std::cout << "1 row inserted.\n";
}

}