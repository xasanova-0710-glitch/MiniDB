#pragma once

#include <variant>
#include <string>
#include <sstream>
#include <stdexcept>
#include <type_traits>
#include <iomanip>
#include <limits>
#include <cmath>
#include <cctype>
#include <utility>

using Value = std::variant<int, double, std::string>; //одно из int, double, string

inline Value parseValue(const std::string& token) { //пытается определить тип
    if (token.empty()) {
        throw std::invalid_argument("Empty value");
    }

    if (token.front() == '"' || token.back() == '"') {
        if (token.size() < 2 || token.front() != '"' || token.back() != '"') {
            throw std::invalid_argument("Invalid string value: " + token);
        }

        std::istringstream input(token);
        std::string result;
        input >> std::quoted(result);

        if (!input || input.peek() != std::char_traits<char>::eof()) {
            throw std::invalid_argument("Invalid string value: " + token);
        }

        return result;
    }

    bool numeric = std::isdigit(static_cast<unsigned char>(token[0]));

    if (token[0] == '+' || token[0] == '-') {
        numeric = token.size() > 1 &&
            (std::isdigit(static_cast<unsigned char>(token[1])) ||
             (token[1] == '.' && token.size() > 2 &&
              std::isdigit(static_cast<unsigned char>(token[2]))));
    }
    else if (token[0] == '.') {
        numeric = token.size() > 1 &&
            std::isdigit(static_cast<unsigned char>(token[1]));
    }

    if (numeric) {
        try {
            size_t pos = 0;
            int value = std::stoi(token, &pos); //int

            if (pos == token.size()) {
                return value;
            }
        }
        catch (const std::out_of_range&) {
            //Пробуем разобрать значение как double
        }
        catch (const std::invalid_argument&) {
            //Пробуем разобрать значение как double
        }

        try {
            size_t pos = 0;
            double value = std::stod(token, &pos); //double

            if (pos != token.size() || !std::isfinite(value)) {
                throw std::invalid_argument("Invalid numeric value: " + token);
            }

            return value;
        }
        catch (const std::exception&) {
            throw std::invalid_argument("Invalid numeric value: " + token);
        }
    }

    return token;
}

inline std::string valueToString(const Value& value, bool quoteString = false) //обратная операция (из int в string), для печати
{
    if (std::holds_alternative<int>(value))
        return std::to_string(std::get<int>(value));

    if (std::holds_alternative<double>(value))
    {
        std::ostringstream out;
        out << std::setprecision(15) << std::get<double>(value);
        return out.str();
    }

    const std::string& str = std::get<std::string>(value);

    if (quoteString)
    {
        std::ostringstream out;
        out << std::quoted(str);
        return out.str();
    }

    return str;
}

inline void writeValue(std::ostream& output, const Value& value) { //сериализация в файл с префиксом
    std::visit(
        [&output](const auto& item) {
            using T = std::decay_t<decltype(item)>;

            if constexpr (std::is_same_v<T, int>) {
                output << "I " << item;
            }
            else if constexpr (std::is_same_v<T, double>) {
                output << "D "
                       << std::setprecision(
                              std::numeric_limits<double>::max_digits10
                          )
                       << item;
            }
            else {
                output << "S " << std::quoted(item);
            }
        },
        value
    );
}

inline Value readValue(std::istream& input) { //читает префикс и соответствующее значение
    char type;
    input >> type;

    if (!input) {
        throw std::runtime_error("Cannot read value type");
    }

    if (type == 'I') {
        int value;
        input >> value;

        if (!input) {
            throw std::runtime_error("Invalid integer value");
        }

        return value;
    }

    if (type == 'D') {
        double value;
        input >> value;

        if (!input || !std::isfinite(value)) {
            throw std::runtime_error("Invalid double value");
        }

        return value;
    }

    if (type == 'S') {
        std::string value;
        input >> std::quoted(value);

        if (!input) {
            throw std::runtime_error("Invalid string value");
        }

        return value;
    }

    throw std::runtime_error("Unknown value type");
}
