
#include <gtest/gtest.h>

#include <thread>
#include <chrono>
#include <memory>
#include <string>
#include <cstring>
#include <utility>

#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

#include "Server.hpp"
#include "IOrderBook.hpp"
#include "IBuilder.hpp"
#include "MultiMapOrderBookBuilder.hpp"


namespace
{
    constexpr int TEST_PORT = 8080;

    std::string send_order(const std::string& msg)
    {
        int sock = socket(AF_INET, SOCK_STREAM, 0);

        if (sock < 0)
            return "SOCKET_ERROR";

        sockaddr_in serv_addr{};
        serv_addr.sin_family = AF_INET;
        serv_addr.sin_port = htons(TEST_PORT);

        inet_pton(AF_INET, "127.0.0.1", &serv_addr.sin_addr);

        if (connect(sock, (sockaddr*)&serv_addr, sizeof(serv_addr)) < 0)
        {
            close(sock);
            return "CONNECTION_ERROR";
        }

        ssize_t sent = send(sock, msg.c_str(), msg.size(), 0);

        if (sent < 0)
        {
            close(sock);
            return "SEND_ERROR";
        }

        char buffer[1024] = {0};

        ssize_t bytes_read = read(sock, buffer, sizeof(buffer));

        close(sock);

        if (bytes_read <= 0)
            return "READ_ERROR";

        return std::string(buffer, bytes_read);
    }

    std::unique_ptr<IOrderBook> createOrderBook()
    {
        std::unique_ptr<IBuilder> builder =
            std::make_unique<MultiMapOrderBookBuilder>();

        return builder->build();
    }
}


// Test that the server accepts a valid order
TEST(IntegrationTest, BasicOrderAccepted)
{
    Server server(createOrderBook(), TEST_PORT);

    server.start();

    std::this_thread::sleep_for(
        std::chrono::milliseconds(200)
    );

    std::string response = send_order("BUY,100,10\n");

    EXPECT_EQ(response, "OK\n");

    server.stop();
}


// Test that the server accepts multiple orders
TEST(IntegrationTest, MultipleOrdersAccepted)
{
    Server server(createOrderBook(), TEST_PORT);

    server.start();

    std::this_thread::sleep_for(
        std::chrono::milliseconds(200)
    );

    std::string buyResponse = send_order("BUY,100,10\n");
    std::string sellResponse = send_order("SELL,110,10\n");

    EXPECT_EQ(buyResponse, "OK\n");
    EXPECT_EQ(sellResponse, "OK\n");

    server.stop();
}


// Test that matching orders are accepted
TEST(IntegrationTest, MatchingOrdersAccepted)
{
    Server server(createOrderBook(), TEST_PORT);

    server.start();

    std::this_thread::sleep_for(
        std::chrono::milliseconds(200)
    );

    std::string buyResponse = send_order("BUY,120,10\n");
    std::string sellResponse = send_order("SELL,110,10\n");

    EXPECT_EQ(buyResponse, "OK\n");
    EXPECT_EQ(sellResponse, "OK\n");

    server.stop();
}
