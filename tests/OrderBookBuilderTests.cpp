
#include <gtest/gtest.h>
#include <memory>

#include "Order.hpp"
#include "IOrderBook.hpp"
#include "MultiMapOrderBookBuilder.hpp"


TEST(OrderBookBuilderTest, BuildsValidOrderBook)
{
    MultiMapOrderBookBuilder builder;

    std::unique_ptr<IOrderBook> ob = builder.build();

    EXPECT_NE(ob, nullptr);
}


TEST(OrderBookBuilderTest, BuyOrderCanBeAdded)
{
    MultiMapOrderBookBuilder builder;
    auto ob = builder.build();

    ASSERT_NE(ob, nullptr);

    EXPECT_NO_THROW(
        ob->AddOrder(Order(BUY, 5, 100.0))
    );
}


TEST(OrderBookBuilderTest, SellOrderCanBeAdded)
{
    MultiMapOrderBookBuilder builder;
    auto ob = builder.build();

    ASSERT_NE(ob, nullptr);

    EXPECT_NO_THROW(
        ob->AddOrder(Order(SELL, 2, 105.0))
    );
}


TEST(OrderBookBuilderTest, MultipleOrdersCanBeAdded)
{
    MultiMapOrderBookBuilder builder;
    auto ob = builder.build();

    ASSERT_NE(ob, nullptr);

    EXPECT_NO_THROW(
        ob->AddOrder(Order(BUY, 1, 100.0))
    );

    EXPECT_NO_THROW(
        ob->AddOrder(Order(SELL, 2, 105.0))
    );
}


TEST(OrderBookBuilderTest, MatchingAlgorithmIsConfigured)
{
    MultiMapOrderBookBuilder builder;

    auto ob = builder.build();

    ASSERT_NE(ob, nullptr);

    EXPECT_NO_THROW(
        ob->MatchOrders()
    );
}


TEST(OrderBookBuilderTest, AddOrderAndMatchCanBeCalled)
{
    MultiMapOrderBookBuilder builder;
    auto ob = builder.build();

    ASSERT_NE(ob, nullptr);

    EXPECT_NO_THROW(
        ob->addOrderAndMatch(Order(BUY, 1, 120.0))
    );
}


TEST(OrderBookBuilderTest, CancelNonExistentOrderReturnsFalse)
{
    MultiMapOrderBookBuilder builder;
    auto ob = builder.build();

    ASSERT_NE(ob, nullptr);

    EXPECT_FALSE(ob->CancelOrder(99999));
}


TEST(OrderBookBuilderTest, CancelExistingOrderReturnsTrue)
{
    MultiMapOrderBookBuilder builder;
    auto ob = builder.build();

    ASSERT_NE(ob, nullptr);

    Order buyOrder(BUY, 5, 100.0);

    ob->AddOrder(buyOrder);

    EXPECT_TRUE(ob->CancelOrder(buyOrder.getID()));
}
