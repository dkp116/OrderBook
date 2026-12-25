#include <gtest/gtest.h>

#include "Order.hpp"
#include "MultiMapOrderBook.hpp"
#include "MultiMapOrderBookBuilder.hpp"


TEST(OrderBookBuilderTest, EmptyOrderBook)
{
    MultiMapOrderBookBuilder builder;
    MultiMapOrderBook ob = builder.build();

    EXPECT_TRUE(ob.getBidsMap().empty());
    EXPECT_TRUE(ob.getAsksMap().empty());
}


TEST(OrderBookBuilderTest, BuyOrderAddedToBuySide)
{
    MultiMapOrderBookBuilder builder;
    MultiMapOrderBook ob = builder.build();

    ob.AddOrder(Order(BUY, 5, 100.0));

    EXPECT_EQ(ob.getBidsMap().size(), 1);
    EXPECT_EQ(ob.getAsksMap().size(), 0);
}


TEST(OrderBookBuilderTest, SellOrderAddedToSellSide)
{
    MultiMapOrderBookBuilder builder;
    MultiMapOrderBook ob = builder.build();

    ob.AddOrder(Order(SELL, 2, 105.0));

    EXPECT_EQ(ob.getBidsMap().size(), 0);
    EXPECT_EQ(ob.getAsksMap().size(), 1);
}


TEST(OrderBookBuilderTest, MultipleOrdersAddedCorrectly)
{
    MultiMapOrderBookBuilder builder;
    MultiMapOrderBook ob = builder.build();

    ob.AddOrder(Order(BUY, 1, 100.0));
    ob.AddOrder(Order(SELL, 2, 105.0));

    EXPECT_EQ(ob.getBidsMap().size(), 1);
    EXPECT_EQ(ob.getAsksMap().size(), 1);
}


TEST(OrderBookBuilderTest, ReorderWhenMultipleBuyOrders)
{
    MultiMapOrderBookBuilder builder;
    MultiMapOrderBook ob = builder.build();

    ob.AddOrder(Order(BUY, 1, 100.0));
    ob.AddOrder(Order(BUY, 1, 105.0));
    ob.AddOrder(Order(BUY, 1, 102.0));

    auto it = ob.getBidsMap().begin();

    EXPECT_DOUBLE_EQ(it->second.getPrice(), 105.0);
    ++it;
    EXPECT_DOUBLE_EQ(it->second.getPrice(), 102.0);
    ++it;
    EXPECT_DOUBLE_EQ(it->second.getPrice(), 100.0);
}


TEST(OrderBookBuilderTest, ReorderWhenMultipleSellOrders)
{
    MultiMapOrderBookBuilder builder;
    MultiMapOrderBook ob = builder.build();

    ob.AddOrder(Order(SELL, 1, 100.0));
    ob.AddOrder(Order(SELL, 1, 105.0));
    ob.AddOrder(Order(SELL, 1, 102.0));

    auto it = ob.getAsksMap().begin();

    EXPECT_DOUBLE_EQ(it->second.getPrice(), 100.0);
    ++it;
    EXPECT_DOUBLE_EQ(it->second.getPrice(), 102.0);
    ++it;
    EXPECT_DOUBLE_EQ(it->second.getPrice(), 105.0);
}


TEST(OrderBookBuilderTest, AddOrderAndMatchTriggersMatching)
{
    MultiMapOrderBookBuilder builder;
    MultiMapOrderBook ob = builder.build();

    ob.addOrderAndMatch(Order(BUY, 1, 120.0));
    ob.addOrderAndMatch(Order(SELL, 1, 110.0));

    EXPECT_TRUE(ob.getBidsMap().empty());
    EXPECT_TRUE(ob.getAsksMap().empty());
}


TEST(OrderBookBuilderTest, NoMatchWhenPricesDoNotCross)
{
    MultiMapOrderBookBuilder builder;
    MultiMapOrderBook ob = builder.build();

    ob.addOrderAndMatch(Order(BUY, 1, 100.0));
    ob.addOrderAndMatch(Order(SELL, 1, 110.0));

    EXPECT_EQ(ob.getBidsMap().size(), 1);
    EXPECT_EQ(ob.getAsksMap().size(), 1);
}


TEST(OrderBookBuilderTest, PartialFillKeepsRemainingQuantity)
{
    MultiMapOrderBookBuilder builder;
    MultiMapOrderBook ob = builder.build();

    ob.AddOrder(Order(BUY, 5, 120.0));
    ob.addOrderAndMatch(Order(SELL, 2, 110.0));

    EXPECT_EQ(ob.getBidsMap().begin()->second.getQuantity(), 3);
    EXPECT_TRUE(ob.getAsksMap().empty());
}


TEST(OrderBookBuilderTest, CancelOrderRemovesBuyOrder)
{
    MultiMapOrderBookBuilder builder;
    MultiMapOrderBook ob = builder.build();

    Order buyOrder(BUY, 5, 100.0);
    ob.AddOrder(buyOrder);

    bool canceled = ob.CancelOrder(buyOrder.getID());

    EXPECT_TRUE(canceled);
    EXPECT_TRUE(ob.getBidsMap().empty());
}


TEST(OrderBookBuilderTest, CancelOrderRemovesSellOrder)
{
    MultiMapOrderBookBuilder builder;
    MultiMapOrderBook ob = builder.build();

    Order sellOrder(SELL, 3, 105.0);
    ob.AddOrder(sellOrder);

    bool canceled = ob.CancelOrder(sellOrder.getID());

    EXPECT_TRUE(canceled);
    EXPECT_TRUE(ob.getAsksMap().empty());
}


TEST(OrderBookBuilderTest, CancelNonExistentOrderReturnsFalse)
{
    MultiMapOrderBookBuilder builder;
    MultiMapOrderBook ob = builder.build();

    bool canceled = ob.CancelOrder(99999);

    EXPECT_FALSE(canceled);
}


TEST(OrderBookBuilderTest, CancelOrderPreventsMatching)
{
    MultiMapOrderBookBuilder builder;
    MultiMapOrderBook ob = builder.build();

    Order buyOrder(BUY, 1, 120.0);
    ob.AddOrder(buyOrder);

    Order sellOrder(SELL, 1, 110.0);
    ob.AddOrder(sellOrder);

    EXPECT_EQ(ob.getBidsMap().size(), 1);
    EXPECT_EQ(ob.getAsksMap().size(), 1);

    bool canceled = ob.CancelOrder(buyOrder.getID());

    EXPECT_TRUE(canceled);

    ob.MatchOrders();

    EXPECT_TRUE(ob.getBidsMap().empty());
    EXPECT_EQ(ob.getAsksMap().size(), 1);
}
