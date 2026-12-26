
#pragma once

#include "IBuilder.hpp"
#include "IOrderBook.hpp"
#include <memory>
#include <utility>

class Director {
private:
    std::unique_ptr<IBuilder> builder;

public:
    explicit Director(std::unique_ptr<IBuilder> builder_)
        : builder(std::move(builder_)) {}

    std::unique_ptr<IOrderBook> build() {
        return builder->build();
    }
};
