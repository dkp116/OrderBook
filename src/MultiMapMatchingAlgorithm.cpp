
#include "MultiMapMatchingAlgorithm.hpp"

#include <algorithm>
#include <stdexcept>

MultiMapMatchingAlgorithm::MultiMapMatchingAlgorithm(
    std::shared_ptr<ILogger> logger_
)
    : logger(std::move(logger_))
{
    if (!logger)
    {
        throw std::invalid_argument("Logger cannot be nullptr");
    }
}

// Check that both sides of the order book contain orders
bool MultiMapMatchingAlgorithm::anyOrdersToMatch()
{
    if (!Bids || !Asks)
        return false;

    return !Bids->empty() && !Asks->empty();
}

// Check whether the highest bid crosses the lowest ask
bool MultiMapMatchingAlgorithm::validateOrdersToMatch()
{
    if (!Bids || !Asks)
        return false;

    if (Bids->empty() || Asks->empty())
        return false;

    const Order& topBuyOrder = Bids->begin()->second;
    const Order& topAskOrder = Asks->begin()->second;

    return topBuyOrder.getPrice() >= topAskOrder.getPrice();
}

// Execute a trade between the top bid and top ask
void MultiMapMatchingAlgorithm::FillOrder()
{
    if (!Bids || !Asks)
        return;

    if (Bids->empty() || Asks->empty())
        return;

    Order& topBuyOrder = Bids->begin()->second;
    Order& topAskOrder = Asks->begin()->second;

    int tradeQty = std::min(
        topBuyOrder.getQuantity(),
        topAskOrder.getQuantity()
    );

    if (tradeQty <= 0)
        return;

    // Execute at the ask price
    double executionPrice = topAskOrder.getPrice();

    LogTrade(
        topBuyOrder.getID(),
        topAskOrder.getID(),
        executionPrice,
        tradeQty
    );

    // Update remaining quantities
    topBuyOrder.newQuantity(
        topBuyOrder.getQuantity() - tradeQty
    );

    topAskOrder.newQuantity(
        topAskOrder.getQuantity() - tradeQty
    );
}

// Remove fully filled orders and their iterator references
void MultiMapMatchingAlgorithm::CleanOrders()
{
    if (!Bids || !Asks || !bidIterators || !askIterators)
        return;

    // Clean fully filled buy orders
    while (
        !Bids->empty() &&
        Bids->begin()->second.getQuantity() <= 0
    )
    {
        auto it = Bids->begin();

        uint64_t id = it->second.getID();

        Bids->erase(it);
        bidIterators->erase(id);
    }

    // Clean fully filled sell orders
    while (
        !Asks->empty() &&
        Asks->begin()->second.getQuantity() <= 0
    )
    {
        auto it = Asks->begin();

        uint64_t id = it->second.getID();

        Asks->erase(it);
        askIterators->erase(id);
    }
}

// Match orders until no more trades can occur
void MultiMapMatchingAlgorithm::matchTopOfBook()
{
    if (!Bids || !Asks || !bidIterators || !askIterators)
        return;

    while (anyOrdersToMatch() && validateOrdersToMatch())
    {
        FillOrder();

        CleanOrders();
    }
}

// Log executed trades
void MultiMapMatchingAlgorithm::LogTrade(
    uint64_t bidID,
    uint64_t askID,
    double priceExecuted,
    int quantity
)
{
    logger->logTrade(
        bidID,
        askID,
        priceExecuted,
        quantity
    );
}

// Connect the matching algorithm to the order book containers
void MultiMapMatchingAlgorithm::UpdateBidAndAsk(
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
)
{
    Bids = &Bids_;
    Asks = &Asks_;

    bidIterators = &bidIterators_;
    askIterators = &askIterators_;
}
