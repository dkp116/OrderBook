
#ifndef MULTIMAPORDERBOOKBUILDER_HPP
#define MULTIMAPORDERBOOKBUILDER_HPP

#include "IBuilder.hpp"
#include "MultiMapOrderBook.hpp"
#include <utility>

class MultiMapOrderBookBuilder : public IBuilder {
private:
    MultiMapOrderBook orderBook_;

public:
     MultiMapOrderBookBuilder() = default;
    
    void setMathchingAlgorithm() override{
         orderBook_.setMatchingAlgorithm(std::make_unique<MultiMapMatchingAlgorithm>(std::make_shared<SpdlogLogger>()));
        //  orderBook_.setMatchingAlgorithm();
    }

    MultiMapOrderBook build() {
        setMathchingAlgorithm();
        return std::move(orderBook_);
    }

};

#endif
