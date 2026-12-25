#ifndef IORDERBOOK_HPP
#define IORDERBOOK_HPP

#include "Order.hpp"

class IOrderBook{
    virtual void AddOrder(const Order &newOrderPlaced) = 0;
    virtual void MatchOrders() = 0;
    virtual void addOrderAndMatch(const Order &newOrderPlaced) = 0;
    virtual bool CancelOrder(uint64_t orderID) = 0;
    virtual void setMatchingAlgorithm(std::unique_ptr<IMatchingAlgorithm> algorithm) = 0;

};

#endif