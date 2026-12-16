#pragma once
//проверяет подходит ли под условие
#include <memory>
#include <string>
#include <stdexcept>
#include <variant>
#include <utility>

#include "Value.hpp"
#include "Record.hpp"

inline bool isNumeric(const Value& value) { //int or double
    return std::holds_alternative<int>(value) ||
           std::holds_alternative<double>(value);
}

inline double toDouble(const Value& value) { //приводит int к double (для сравнения)
    if (std::holds_alternative<int>(value)) {
        return static_cast<double>(std::get<int>(value));
    }

    if (std::holds_alternative<double>(value)) {
        return std::get<double>(value);
    }

    throw std::invalid_argument("Value is not numeric");
}

inline bool valuesEqual(const Value& left, const Value& right) { //проверяет равенство
    if (isNumeric(left) && isNumeric(right)) {
        return toDouble(left) == toDouble(right);
    }

    if (left.index() != right.index()) {
        return false;
    }

    return left == right;
}

inline bool valuesGreater(const Value& left, const Value& right) {
    if (isNumeric(left) && isNumeric(right)) {
        return toDouble(left) > toDouble(right);
    }

    if (std::holds_alternative<std::string>(left) &&
        std::holds_alternative<std::string>(right)) {
        return std::get<std::string>(left) > std::get<std::string>(right);
    }

    return false;
}

inline bool valuesLess(const Value& left, const Value& right) {
    if (isNumeric(left) && isNumeric(right)) {
        return toDouble(left) < toDouble(right);
    }

    if (std::holds_alternative<std::string>(left) &&
        std::holds_alternative<std::string>(right)) {
        return std::get<std::string>(left) < std::get<std::string>(right);
    }

    return false;
}

class Condition { //базовый хранит имя колонки, с чем сравнивать, объявляет прошло ли сравнение
public:
    Condition(std::string column, Value value)
        : column_(std::move(column)),
          value_(std::move(value)) {}

    virtual ~Condition() = default;

    virtual bool match(const Record& record, size_t index) const = 0;

    const std::string& column() const {
        return column_;
    }

    const Value& value() const {
        return value_;
    }

protected:
    std::string column_;
    Value value_;
};

class EqualsCondition : public Condition {
public:
    using Condition::Condition;

    bool match(const Record& record, size_t index) const override {
        return valuesEqual(record.values().at(index), value_);
    }
};

class GreaterCondition : public Condition {
public:
    using Condition::Condition;

    bool match(const Record& record, size_t index) const override {
        return valuesGreater(record.values().at(index), value_);
    }
};

class LessCondition : public Condition {
public:
    using Condition::Condition;

    bool match(const Record& record, size_t index) const override {
        return valuesLess(record.values().at(index), value_);
    }
};

class GreaterEqualCondition : public Condition {
public:
    using Condition::Condition;

    bool match(const Record& record, size_t index) const override {
        const auto& current = record.values().at(index);
        return valuesGreater(current, value_) || valuesEqual(current, value_);
    }
};

class LessEqualCondition : public Condition {
public:
    using Condition::Condition;

    bool match(const Record& record, size_t index) const override {
        const auto& current = record.values().at(index);
        return valuesLess(current, value_) || valuesEqual(current, value_);
    }
};

class NotEqualsCondition : public Condition {
public:
    using Condition::Condition;

    bool match(const Record& record, size_t index) const override {
        return !valuesEqual(record.values().at(index), value_);
    }
};

class ConditionFactory {
public:
    static std::unique_ptr<Condition> create(
        const std::string& op,
        const std::string& column,
        const Value& value
    ) {
        if (op == "=") {
            return std::make_unique<EqualsCondition>(column, value);
        }

        if (op == "!=") {
            return std::make_unique<NotEqualsCondition>(column, value);
        }

        if (op == ">") {
            return std::make_unique<GreaterCondition>(column, value);
        }

        if (op == "<") {
            return std::make_unique<LessCondition>(column, value);
        }

        if (op == ">=") {
            return std::make_unique<GreaterEqualCondition>(column, value);
        }

        if (op == "<=") {
            return std::make_unique<LessEqualCondition>(column, value);
        }

        throw std::invalid_argument("Unknown operator: " + op);
    }
};
