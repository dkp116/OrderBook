#include <gtest/gtest.h>
#include <memory>
#include <type_traits>

#include "Director.hpp"
#include "IBuilder.hpp"
#include "IOrderBook.hpp"
#include "MultiMapOrderBookBuilder.hpp"

TEST(DirectorTest, ConstructorInitializesBuilder) {

    // Arrange
    std::unique_ptr<IBuilder> builder =
        std::make_unique<MultiMapOrderBookBuilder>();

    // Act
    Director director(std::move(builder));

    auto orderBook = director.build();

    // Assert
    ASSERT_NE(orderBook, nullptr);

    EXPECT_TRUE((std::is_same_v<
        decltype(orderBook),
        std::unique_ptr<IOrderBook>
    >));
}