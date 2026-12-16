#pragma once
//знать имя колонки, ее тип и проверка подходит ли значение
#include <memory>
#include <string>
#include <stdexcept>
#include <cctype>
#include <utility>

#include "Value.hpp"
//баз класс, хранит name, говорит, подходит ли значение, 
//наследники реализуют подходит ли значение и строку для describe и сохранения в файл
class Column {
public:
    explicit Column(std::string name)
        : name_(std::move(name)) {}

    virtual ~Column() = default;

    const std::string& name() const {
        return name_;
    }

    virtual bool validate(const Value& value) const = 0;

    virtual std::string typeName() const = 0;

protected:
    std::string name_;
};

class IntColumn : public Column { 
public:
    using Column::Column;

    bool validate(const Value& value) const override {
        return std::holds_alternative<int>(value);
    }

    std::string typeName() const override {
        return "INT";
    }
};

class DoubleColumn : public Column {
public:
    using Column::Column;

    bool validate(const Value& value) const override {
        return std::holds_alternative<double>(value);
    }

    std::string typeName() const override {
        return "DOUBLE";
    }
};

class StringColumn : public Column {
public:
    using Column::Column;

    bool validate(const Value& value) const override {
        return std::holds_alternative<std::string>(value);
    }

    std::string typeName() const override {
        return "STRING";
    }
};

class ColumnFactory { 
public:
    static std::unique_ptr<Column> create( //создает колонку в зависимости от типа и делает верхний регистр
        const std::string& type,
        const std::string& name
    ) {
        std::string normalizedType = type;

        for (char& c : normalizedType) {
            c = static_cast<char>(
                std::toupper(static_cast<unsigned char>(c))
            );
        }

        if (normalizedType == "INT") {
            return std::make_unique<IntColumn>(name);
        }

        if (normalizedType == "DOUBLE") {
            return std::make_unique<DoubleColumn>(name);
        }

        if (normalizedType == "STRING") {
            return std::make_unique<StringColumn>(name);
        }

        throw std::invalid_argument(
            "Unknown column type: " + type
        );
    }
};