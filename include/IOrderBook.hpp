#ifndef IORDERBOOK_HPP
#define IORDERBOOK_HPP

#include <memory>
#include "IMatchingAlgorithm.hpp"

class IOrderBook {
public:
    virtual ~IOrderBook() = default;

    virtual void AddOrder(const Order& newOrderPlaced) = 0;
    virtual void MatchOrders() = 0;
    virtual void addOrderAndMatch(const Order& newOrderPlaced) = 0;
    virtual bool CancelOrder(uint64_t orderID) = 0;

    virtual void setMatchingAlgorithm(
        std::unique_ptr<IMatchingAlgorithm> algorithm
    ) = 0;

    // virtual void getBidsMap() = 0;
};

#endif