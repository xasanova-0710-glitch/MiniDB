#pragma once //обертка для Value, чтобы можно бвло загрузить метаданные (типа id)

#include <vector>
#include <utility>

#include "Value.hpp"

class Record {
public:
    explicit Record(std::vector<Value> values)
        : values_(std::move(values)) {}

    const std::vector<Value>& values() const {
        return values_;
    }

    std::vector<Value>& values() {
        return values_;
    }

private:
    std::vector<Value> values_;
};