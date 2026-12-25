#ifndef MULTIMAPORDERBOOK_HPP
#define MULTIMAPORDERBOOK_HPP

#include "Order.hpp"
#include "MultiMapMatchingAlgorithm.hpp"
#include "SpdlogLogger.hpp"
#include "IOrderBook.hpp"
#include <map>
#include <unordered_map>
#include <functional>
#include <memory>

class MultiMapOrderBook : public IOrderBook
{
private:
    std::multimap<double, Order, std::greater<double>> Bids;
    std::multimap<double, Order, std::less<double>> Asks;
    std::unordered_map<uint64_t, typename std::multimap<double, Order, std::greater<double>>::iterator> bidIterators;
    std::unordered_map<uint64_t, typename std::multimap<double, Order, std::less<double>>::iterator> askIterators;
    std::shared_ptr<ILogger> logger;
    std::unique_ptr<IMatchingAlgorithm> matchingAlgorithm;

public:
    MultiMapOrderBook()
        : logger(std::make_shared<SpdlogLogger>()) {}

    void AddOrder(const Order &newOrderPlaced);
    void MatchOrders();
    void addOrderAndMatch(const Order &newOrderPlaced);
    bool CancelOrder(uint64_t orderID);
    const std::multimap<double, Order, std::greater<double>>& getBidsMap() const { return Bids; }
    const std::multimap<double, Order, std::less<double>>& getAsksMap() const { return Asks; }
    const std::unordered_map<uint64_t, typename std::multimap<double, Order, std::greater<double>>::iterator> & getBidIterators() const { return bidIterators; }
    const std::unordered_map<uint64_t, typename std::multimap<double, Order, std::less<double>>::iterator> & getAskIterators() const { return askIterators; }
    void setMatchingAlgorithm(std::unique_ptr<IMatchingAlgorithm> algorithm) override;
};

#endif