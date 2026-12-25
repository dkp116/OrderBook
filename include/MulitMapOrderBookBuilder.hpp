
#ifndef MULTIMAPORDERBOOKBUILDER_HPP
#define MULTIMAPORDERBOOKBUILDER_HPP

#include "IBuilder.hpp"
#include "MultiMapOrderBook.hpp"

class MultiMapOrderBookBuilder : public IBuilder {
private:
    MultiMapOrderBook orderBook_;

public:
    explicit MultiMapOrderBookBuilder(
        
    )
    {
        orderBook_.setMatchingAlgorithm(std::make_unique<MultiMapMatchingAlgorithm>());
    }
};

#endif
