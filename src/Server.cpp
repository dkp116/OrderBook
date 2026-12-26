
#include "Server.hpp"

#include <iostream>
#include <sstream>
#include <mutex>
#include <cstring>
#include <string>
#include <utility>

#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>

#include "Order.hpp"

namespace
{
    Type parseType(const std::string& s)
    {
        return (s == "BUY") ? BUY : SELL;
    }

    Order parseOrder(const std::string& msg)
    {
        std::stringstream ss(msg);

        std::string typeStr;
        double price;
        int qty;

        std::getline(ss, typeStr, ',');
        ss >> price;
        ss.ignore();
        ss >> qty;

        return Order(parseType(typeStr), qty, price);
    }
}

Server::Server(std::unique_ptr<IOrderBook> orderBook, int port)
    : port_(port),
      server_fd_(-1),
      orderBook_(std::move(orderBook)),
      running_(false)
{
}

void Server::start()
{
    running_ = true;
    server_thread_ = std::thread(&Server::run, this);
}

void Server::stop()
{
    running_ = false;

    // Connect to self to unblock accept()
    int sock = socket(AF_INET, SOCK_STREAM, 0);

    if (sock >= 0)
    {
        sockaddr_in addr{};
        addr.sin_family = AF_INET;
        addr.sin_port = htons(port_);
        addr.sin_addr.s_addr = htonl(INADDR_LOOPBACK);

        connect(sock, (sockaddr*)&addr, sizeof(addr));
        close(sock);
    }

    if (server_thread_.joinable())
        server_thread_.join();
}

void Server::run()
{
    server_fd_ = socket(AF_INET, SOCK_STREAM, 0);

    if (server_fd_ < 0)
        return;

    int opt = 1;
    setsockopt(server_fd_, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

    sockaddr_in address{};
    address.sin_family = AF_INET;
    address.sin_port = htons(port_);
    address.sin_addr.s_addr = INADDR_ANY;

    if (bind(server_fd_, (sockaddr*)&address, sizeof(address)) < 0)
    {
        close(server_fd_);
        server_fd_ = -1;
        running_ = false;
        return;
    }

    if (listen(server_fd_, 10) < 0)
    {
        close(server_fd_);
        server_fd_ = -1;
        running_ = false;
        return;
    }

    while (running_)
    {
        int client_fd = accept(server_fd_, nullptr, nullptr);

        if (client_fd < 0)
        {
            if (!running_)
                break;

            continue;
        }

        if (!running_)
        {
            close(client_fd);
            break;
        }

        std::thread(&Server::handleClient, this, client_fd).detach();
    }

    close(server_fd_);
    server_fd_ = -1;
}

void Server::handleClient(int client_fd)
{
    char buffer[1024] = {0};

    ssize_t bytes_read = read(client_fd, buffer, sizeof(buffer) - 1);

    if (bytes_read <= 0)
    {
        close(client_fd);
        return;
    }

    std::string msg(buffer, bytes_read);

    try
    {
        Order order = parseOrder(msg);

        {
            std::lock_guard<std::mutex> lock(ob_mutex_);
            orderBook_->addOrderAndMatch(order);
        }

        std::string response = "OK\n";
        send(client_fd, response.c_str(), response.size(), 0);
    }
    catch (...)
    {
        std::string response = "ERROR\n";
        send(client_fd, response.c_str(), response.size(), 0);
    }

    close(client_fd);
}
