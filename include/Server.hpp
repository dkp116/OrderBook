#pragma once

#include <atomic>
#include <thread>
#include <mutex>

#include "MultiMapOrderBook.hpp"

class Server
{
public:
    explicit Server(
        MultiMapOrderBook& matchingAlgorithm,
        int port = 8080
    );

    void start();
    void stop();

private:
    void run();
    void handleClient(int client_fd);

private:
    int port_;
    int server_fd_;

    MultiMapOrderBook& orderBook_;
    std::mutex ob_mutex_;

    std::atomic<bool> running_;
    std::thread server_thread_;
};