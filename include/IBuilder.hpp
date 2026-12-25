//To build the different orderbooks
#ifndef IBUILDER_HPP
#define IBUILDER_HPP
#include "IMatchingAlgorithm.hpp"
#include <memory>

class IBuilder{
    private:
    std::unique_ptr<IMatchingAlgorithm> matchingAlgorithm_;
public:
    virtual void setMathchingAlgorithm() = 0;
};

#endif


