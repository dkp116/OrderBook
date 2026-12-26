#ifndef IMATCHINGALGORITHM_HPP
#define IMATCHINGALGORITHM_HPP
#include "Order.hpp"
#include <map>
#include <unordered_map>
#include "ILogger.hpp"
class IMatchingAlgorithm
{
public:
    IMatchingAlgorithm() = default;
    IMatchingAlgorithm(std::shared_ptr<ILogger> logger);
    virtual ~IMatchingAlgorithm() = default;
    virtual bool anyOrdersToMatch() = 0;
    virtual bool validateOrdersToMatch() = 0;
    virtual void FillOrder() = 0;
    virtual void matchTopOfBook() = 0;
    // below needs to be replaced when better implementation is thought of
    virtual void UpdateBidAndAsk(std::multimap<double, Order, std::greater<double>> &Bids, std::multimap<double, Order, std::less<double>> &Asks, std::unordered_map<uint64_t, typename std::multimap<double, Order, std::greater<double>>::iterator> &bidIterators, std::unordered_map<uint64_t, typename std::multimap<double, Order, std::less<double>>::iterator> &askIterators) = 0;
};

#endif