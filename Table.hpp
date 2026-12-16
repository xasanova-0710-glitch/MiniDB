#pragma once
//одна таблица: колонки + строки + все операции над ними
#include <memory>
#include <vector>
#include <string>
#include <stdexcept>
#include <iostream>
#include <utility>

#include "Column.hpp"
#include "Record.hpp"
#include "Condition.hpp"

class Table {
public:
    explicit Table(std::string name) //создает таблицу с названием
        : name_(std::move(name)) {}

    const std::string& name() const {
        return name_;
    }

    void addColumn(std::unique_ptr<Column> column) { //добавляет новую колонку в таблицу
        if (!column) {
            throw std::invalid_argument("Column cannot be null");
        }

        if (!records_.empty()) {
            throw std::invalid_argument(
                "Cannot add columns after inserting records"
            );
        }

        if (columnIndex(column->name()) >= 0) {
            throw std::invalid_argument(
                "Duplicate column: " + column->name()
            );
        }

        columns_.push_back(std::move(column));
    }

    void insert(const std::vector<Value>& values) { //добавляет новую строку
        if (values.size() != columns_.size()) {
            throw std::invalid_argument("Column count mismatch");
        }

        for (size_t i = 0; i < values.size(); ++i) {
            if (!columns_[i]->validate(values[i])) {
                throw std::invalid_argument(
                    "Type mismatch in column " + columns_[i]->name()
                );
            }
        }

        records_.emplace_back(values);
    }

    int columnIndex(const std::string& name) const { //ищет индекс колонки по названию
        for (size_t i = 0; i < columns_.size(); ++i) {
            if (columns_[i]->name() == name) {
                return static_cast<int>(i);
            }
        }

        return -1;
    }

    void validateCondition(const Condition* condition) const { //проверка существования условия
        if (!condition) {
            return;
        }

        int index = columnIndex(condition->column());

        if (index < 0) {
            throw std::invalid_argument(
                "Unknown column: " + condition->column()
            );
        }

        const Column& column = *columns_[index];
        const Value& value = condition->value();

        bool valid = column.validate(value);

        if (column.typeName() == "INT" ||
            column.typeName() == "DOUBLE") {
            valid = isNumeric(value);
        }

        if (!valid) {
            throw std::invalid_argument(
                "Condition value type mismatch in column " +
                condition->column()
            );
        }
    }

    std::vector<Record> select(const Condition* condition) const { //поиск записей в таблице
        validateCondition(condition);

        std::vector<Record> result;

        for (const auto& record : records_) {
            if (!condition) {
                result.push_back(record);
                continue;
            }

            int index = columnIndex(condition->column());

            if (condition->match(record, static_cast<size_t>(index))) {
                result.push_back(record);
            }
        }

        return result;
    }

    int update( //изменяет значение в определенной колонке
        const std::string& columnName,
        const Value& newValue,
        const Condition* condition
    ) {
        int index = columnIndex(columnName);

        if (index < 0) {
            throw std::invalid_argument(
                "Unknown column: " + columnName
            );
        }

        if (!columns_[index]->validate(newValue)) {
            throw std::invalid_argument(
                "Type mismatch in column " + columnName
            );
        }

        validateCondition(condition);

        int count = 0;

        for (auto& record : records_) {
            bool matches = true;

            if (condition) {
                int conditionIndex = columnIndex(condition->column());

                matches = condition->match(
                    record,
                    static_cast<size_t>(conditionIndex)
                );
            }

            if (matches) {
                record.values()[index] = newValue;
                ++count;
            }
        }

        return count;
    }

    int erase(const Condition* condition) { //удаляет записи из таблицы
        validateCondition(condition);

        int count = 0;
        auto it = records_.begin();

        while (it != records_.end()) {
            bool matches = true;

            if (condition) {
                int index = columnIndex(condition->column());

                matches = condition->match(
                    *it,
                    static_cast<size_t>(index)
                );
            }

            if (matches) {
                it = records_.erase(it);
                ++count;
            }
            else {
                ++it;
            }
        }

        return count;
    }

    void describe() const { //выводит названия колонок и типы
        for (const auto& column : columns_) {
            std::cout << column->name()
                      << " "
                      << column->typeName()
                      << "\n";
        }
    }

    size_t rowCount() const { //количество строк в таблице
        return records_.size();
    }

    const std::vector<std::unique_ptr<Column>>& columns() const { //список всех колонок
        return columns_;
    }

    void print(const std::vector<Record>& rows) const { //выводит переданные записи в консоль в виде таблицы
        for (const auto& column : columns_) {
            std::cout << column->name() << "\t";
        }

        std::cout << "\n";

        for (const auto& record : rows) {
            for (const auto& value : record.values()) {
                std::cout << valueToString(value) << "\t";
            }

            std::cout << "\n";
        }
    }

private:
    std::string name_;
    std::vector<std::unique_ptr<Column>> columns_;
    std::vector<Record> records_;
};