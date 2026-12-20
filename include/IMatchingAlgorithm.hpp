#ifndef IMATCHINGALGORITHM_HPP
#define IMATCHINGALGORITHM_HPP
#include "Order.hpp"

class IMatchingAlgorithm {
public:
    virtual bool anyOrdersToMatch() = 0;
    virtual bool validateOrdersToMatch() = 0;
    virtual void FillOrder() = 0;       
};

#endif