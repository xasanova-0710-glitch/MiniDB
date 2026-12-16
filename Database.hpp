#pragma once

#include <unordered_map>
#include <memory>
#include <string>
#include <iostream>
#include <fstream>
#include <sstream>
#include <stdexcept>
#include <utility>
#include <iomanip>
#include <vector>

#include "Table.hpp"

class Database { //класс управляет несколькими таблицами, он умеет сохранять базу данных в файл и загружать обратно
public:
    void createTable(const std::string& name) { //создает новую таблицу
        if (tables_.count(name)) {
            throw std::invalid_argument("Table exists: " + name);
        }

        tables_.emplace(name, std::make_unique<Table>(name));
    }

    void dropTable(const std::string& name) { //удаляет таблицу
        if (!tables_.erase(name)) {
            throw std::invalid_argument("No such table: " + name);
        }
    }

    Table& get(const std::string& name) { //возвращают таблицу по названию
        auto it = tables_.find(name);

        if (it == tables_.end()) {
            throw std::invalid_argument("No such table: " + name);
        }

        return *it->second;
    }

    void listTables() const { //выводит названия всех таблиц
        for (const auto& item : tables_) {
            std::cout << item.first << "\n";
        }
    }

    void save(const std::string& path) const { //сохраняет всю бд в текстовый файл
        std::ofstream output(path);

        if (!output) {
            throw std::runtime_error("Cannot open file: " + path);
        }

        for (const auto& item : tables_) {
            const std::string& name = item.first;
            const Table& table = *item.second;

            output << "TABLE " << std::quoted(name) << "\n";

            for (const auto& column : table.columns()) {
                output << "COLUMN "
                       << std::quoted(column->name())
                       << " "
                       << column->typeName()
                       << "\n";
            }

            for (const auto& record : table.select(nullptr)) {
                output << "ROW";

                for (const auto& value : record.values()) {
                    output << " ";
                    writeValue(output, value);
                }

                output << "\n";
            }
        }

        if (!output) {
            throw std::runtime_error("Error while saving database");
        }
    }

    void load(const std::string& path) { //загружает базу данных из файла
        std::ifstream input(path);

        if (!input) {
            throw std::runtime_error("Cannot open file: " + path);
        }

        Database temporary;

        std::string line;
        Table* currentTable = nullptr;
        bool hasTables = false;

        while (std::getline(input, line)) {
            if (line.empty()) {
                continue;
            }

            std::istringstream stream(line);

            std::string tag;

            if (!(stream >> tag)) {
                continue;
            }

            if (tag == "TABLE") {
                std::string name;

                if (!(stream >> std::quoted(name)) || name.empty()) {
                    throw std::runtime_error("Invalid TABLE entry");
                }

                stream >> std::ws;

                if (stream.peek() != std::char_traits<char>::eof()) {
                    throw std::runtime_error("Invalid TABLE entry");
                }

                temporary.createTable(name);
                currentTable = &temporary.get(name);
                hasTables = true;
            }
            else if (tag == "COLUMN") {
                if (!currentTable) {
                    throw std::runtime_error(
                        "Bad file: COLUMN before TABLE"
                    );
                }

                std::string columnName;
                std::string columnType;

                if (!(stream >> std::quoted(columnName) >> columnType) ||
                    columnName.empty()) {
                    throw std::runtime_error("Invalid COLUMN entry");
                }

                stream >> std::ws;

                if (stream.peek() != std::char_traits<char>::eof()) {
                    throw std::runtime_error("Invalid COLUMN entry");
                }

                currentTable->addColumn(
                    ColumnFactory::create(columnType, columnName)
                );
            }
            else if (tag == "ROW") {
                if (!currentTable) {
                    throw std::runtime_error(
                        "Bad file: ROW before TABLE"
                    );
                }

                std::vector<Value> values;

                while (true) {
                    stream >> std::ws;

                    if (stream.peek() == std::char_traits<char>::eof()) {
                        break;
                    }

                    values.push_back(readValue(stream));
                }

                currentTable->insert(values);
            }
            else {
                throw std::runtime_error(
                    "Unknown entry in database file: " + tag
                );
            }
        }

        if (input.bad()) {
            throw std::runtime_error("Error while reading database file");
        }

        if (!hasTables) {
            throw std::runtime_error("Database file is empty");
        }

        tables_.swap(temporary.tables_);
            }

private:
    std::unordered_map<std::string, std::unique_ptr<Table>> tables_;
};
