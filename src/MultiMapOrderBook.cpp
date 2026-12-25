#include <algorithm>
#include "MultiMapOrderBook.hpp"

void MultiMapOrderBook::AddOrder(const Order &newOrderPlaced)
{
    if (newOrderPlaced.getType() == Type::BUY)
    {
        auto it = Bids.insert({newOrderPlaced.getPrice(), newOrderPlaced});
        bidIterators[newOrderPlaced.getID()] = it;
    }
    else
    {
        auto it = Asks.insert({newOrderPlaced.getPrice(), newOrderPlaced});
        askIterators[newOrderPlaced.getID()] = it;
    }
}

void MultiMapOrderBook::MatchOrders()       // this needs to be made generic, possibly add to constructor of orderbook in designer
{
    matchingAlgorithm->UpdateBidAndAsk(Bids, Asks, bidIterators, askIterators);
    matchingAlgorithm->matchTopOfBook();
}

void MultiMapOrderBook::addOrderAndMatch(const Order &newOrderPlaced){
    AddOrder(newOrderPlaced);
    MatchOrders();
}

bool MultiMapOrderBook::CancelOrder(uint64_t orderID)
{
    auto bidIt = bidIterators.find(orderID);
    if (bidIt != bidIterators.end())
    {
        Bids.erase(bidIt->second);
        bidIterators.erase(bidIt);
        return true;
    }
    auto askIt = askIterators.find(orderID);
    if (askIt != askIterators.end())
    {
        Asks.erase(askIt->second);
        askIterators.erase(askIt);
        return true;
    }
    return false;
}

void MultiMapOrderBook::setMatchingAlgorithm(std::unique_ptr<IMatchingAlgorithm> algorithm)
{
    matchingAlgorithm = std::move(algorithm);
}