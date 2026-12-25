#include <gtest/gtest.h>

#include "Order.hpp"
#include "MultiMapOrderBook.hpp"
#include "MultiMapOrderBookBuilder.hpp"


TEST(OrderBookBuilderTest, EmptyOrderBook){
    MultiMapOrderBookBuilder orderBookBuilder;
    MultiMapOrderBook orderBook = orderBookBuilder.build();

    EXPECT_TRUE(orderBook.getBidsMap().empty());
    EXPECT_TRUE(orderBook.getAsksMap().empty());
}