#ifndef IBUILDER_HPP
#define IBUILDER_HPP

#include "IOrderBook.hpp"
#include <memory>

class IBuilder {
public:
    virtual ~IBuilder() = default;

    virtual void setMatchingAlgorithm() = 0;

    virtual std::unique_ptr<IOrderBook> build() = 0;
};

#endif