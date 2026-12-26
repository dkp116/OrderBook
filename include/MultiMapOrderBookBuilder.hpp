#ifndef MULTIMAPORDERBOOKBUILDER_HPP
#define MULTIMAPORDERBOOKBUILDER_HPP

#include "IBuilder.hpp"
#include "MultiMapOrderBook.hpp"
#include <memory>

class MultiMapOrderBookBuilder : public IBuilder {
private:
    std::unique_ptr<IOrderBook> orderBook_;

public:
    MultiMapOrderBookBuilder()
        : orderBook_(std::make_unique<MultiMapOrderBook>()) {}

    void setMatchingAlgorithm() override {
        orderBook_->setMatchingAlgorithm(
            std::make_unique<MultiMapMatchingAlgorithm>(
                std::make_shared<SpdlogLogger>()
            )
        );
    }

    std::unique_ptr<IOrderBook> build() override {
        setMatchingAlgorithm();
        return std::move(orderBook_);
    }
};

#endif