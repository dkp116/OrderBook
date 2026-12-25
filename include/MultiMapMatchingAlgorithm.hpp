
#ifndef MULTIMAPMATCHINGALGORITHM_HPP
#define MULTIMAPMATCHINGALGORITHM_HPP

#include "Order.hpp"
#include "SpdlogLogger.hpp"
#include "IMatchingAlgorithm.hpp"

#include <map>
#include <unordered_map>
#include <functional>
#include <memory>
#include <cstdint>

class MultiMapMatchingAlgorithm : public IMatchingAlgorithm
{
private:

    // Non-owning pointers to the order book containers
    std::multimap<double, Order, std::greater<double>>* Bids = nullptr;

    std::multimap<double, Order, std::less<double>>* Asks = nullptr;

    std::unordered_map<
        uint64_t,
        std::multimap<double, Order, std::greater<double>>::iterator
    >* bidIterators = nullptr;

    std::unordered_map<
        uint64_t,
        std::multimap<double, Order, std::less<double>>::iterator
    >* askIterators = nullptr;

    // Shared logger
    std::shared_ptr<ILogger> logger;

public:

    explicit MultiMapMatchingAlgorithm(std::shared_ptr<ILogger> logger_);

    bool anyOrdersToMatch();

    bool validateOrdersToMatch();

    void FillOrder();

    void CleanOrders();

    void matchTopOfBook();

    void LogTrade(
        uint64_t bidID,
        uint64_t askID,
        double priceExecuted,
        int quantity
    );

    void UpdateBidAndAsk(
        std::multimap<double, Order, std::greater<double>>& Bids_,
        std::multimap<double, Order, std::less<double>>& Asks_,
        std::unordered_map<
            uint64_t,
            std::multimap<double, Order, std::greater<double>>::iterator
        >& bidIterators_,
        std::unordered_map<
            uint64_t,
            std::multimap<double, Order, std::less<double>>::iterator
        >& askIterators_
    );
};

#endif
