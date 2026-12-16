#pragma once
//превратить строку в токены и отдельно тело в список значений
#include <string>
#include <vector>
#include <sstream>
#include <stdexcept>
#include <cctype>

inline std::vector<std::string> tokenize(const std::string& line) { //по пробелам разделение
    std::vector<std::string> tokens;
    std::string current;

    bool inQuotes = false;
    bool escaped = false;

    for (char c : line) {
        if (escaped) {
            current += c;
            escaped = false;
            continue;
        }

        if (c == '\\' && inQuotes) {
            current += c;
            escaped = true;
            continue;
        }

        if (c == '"') {
            inQuotes = !inQuotes;
            current += c;
            continue;
        }

        if (std::isspace(static_cast<unsigned char>(c)) && !inQuotes) {
            if (!current.empty()) {
                tokens.push_back(current);
                current.clear();
            }
        }
        else {
            current += c;
        }
    }

    if (inQuotes) {
        throw std::invalid_argument("Unclosed quotation marks");
    }

    if (!current.empty()) {
        tokens.push_back(current);
    }

    return tokens;
}

inline std::vector<std::string> splitValues(const std::string& text) { //режет по запятым
    std::vector<std::string> result;

    std::string current;
    bool inQuotes = false;
    bool escaped = false;

    for (char c : text) {
        if (escaped) {
            current += c;
            escaped = false;
            continue;
        }

        if (c == '\\' && inQuotes) {
            current += c;
            escaped = true;
            continue;
        }

        if (c == '"') {
            inQuotes = !inQuotes;
            current += c;
            continue;
        }

        if (c == ',' && !inQuotes) {
            size_t begin = current.find_first_not_of(" \t");
            size_t end = current.find_last_not_of(" \t");

            if (begin == std::string::npos) {
                throw std::invalid_argument("Empty value");
            }

            result.push_back(
                current.substr(begin, end - begin + 1)
            );

            current.clear();
        }
        else {
            current += c;
        }
    }

    if (inQuotes) {
        throw std::invalid_argument("Unclosed quotation marks");
    }

    size_t begin = current.find_first_not_of(" \t");
    size_t end = current.find_last_not_of(" \t");

    if (begin != std::string::npos) {
        result.push_back(
            current.substr(begin, end - begin + 1)
        );
    }
    else if (!result.empty()) {
        throw std::invalid_argument("Empty value");
    }

    return result;
}

inline std::string upper(std::string text) { //возвращает копию с unsighed char
    for (char& c : text) {
        c = static_cast<char>(
            std::toupper(static_cast<unsigned char>(c))
        );
    }

    return text;
}