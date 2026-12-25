#ifndef MULTIMAPORDERBOOKBUILDER_HPP
#define MULTIMAPORDERBOOKBUILDER_HPP
#include "IBuilder.hpp"
#include "MultiMapOrderBook.hpp"

class MultiMapOrderBookBuilder: public IBuilder {
    private:
    std::unique_ptr<IMatchingAlgorithm> matchingAlgorithm_;
    MultiMapOrderBook orderBook_;
    public:
    MultiMapOrderBookBuilder(std::unique_ptr<IMatchingAlgorithm> matchingAlgorithm): matchingAlgorithm_(std::move(matchingAlgorithm)) {};
    void AddOrderAlgorithm() {
     orderBook_->setMatchingAlgorithm(std::move(matchingAlgorithm_));   //we do not need this move, it is unnesssary here 
    }
};

#endif