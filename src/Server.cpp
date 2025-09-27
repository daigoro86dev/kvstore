#include "Server.hpp"
#include "RESP.hpp"
#include <iostream>
#include <thread>
#include <cstring>
#include <unistd.h>
#include <arpa/inet.h>
#include <csignal>

static Server *globalServer = nullptr;

// Signal handler
void handleSignal(int)
{
    if (globalServer)
    {
        std::cout << "\nShutting down server..." << std::endl;
        globalServer->stop();
    }
}

Server::Server(int port) : port_(port), server_fd_(-1) {}

void Server::start()
{
    globalServer = this; // set global pointer for signal handler
    signal(SIGINT, handleSignal);
    signal(SIGTERM, handleSignal);

    server_fd_ = socket(AF_INET, SOCK_STREAM, 0);
    if (server_fd_ == -1)
    {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    sockaddr_in address{};
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(port_);

    if (bind(server_fd_, (struct sockaddr *)&address, sizeof(address)) < 0)
    {
        perror("bind failed");
        close(server_fd_);
        exit(EXIT_FAILURE);
    }

    if (listen(server_fd_, 5) < 0)
    {
        perror("listen failed");
        close(server_fd_);
        exit(EXIT_FAILURE);
    }

    std::cout << "RESP server started on port " << port_ << std::endl;

    while (running_)
    {
        int clientSocket = accept(server_fd_, nullptr, nullptr);
        if (!running_)
            break; // Exit loop if shutting down
        if (clientSocket < 0)
        {
            if (running_)
                perror("accept failed");
            continue;
        }
        std::thread(&Server::handleClient, this, clientSocket).detach();
    }

    close(server_fd_);
    std::cout << "Server stopped gracefully." << std::endl;
}

void Server::stop()
{
    running_ = false;
    shutdown(server_fd_, SHUT_RDWR); // Unblock accept()
}

void Server::handleClient(int clientSocket)
{
    char buffer[4096] = {0};

    while (running_)
    {
        memset(buffer, 0, sizeof(buffer));
        ssize_t bytesRead = read(clientSocket, buffer, sizeof(buffer) - 1);
        if (bytesRead <= 0)
        {
            close(clientSocket);
            break;
        }

        std::string input(buffer);
        auto parts = RESP::parse(input);
        if (parts.empty())
        {
            auto resp = RESP::error("Invalid command");
            send(clientSocket, resp.c_str(), resp.size(), 0);
            continue;
        }

        std::string cmd = parts[0];
        for (auto &c : cmd)
            c = toupper(c);

        if (cmd == "PING")
        {
            auto resp = RESP::simpleString("PONG");
            send(clientSocket, resp.c_str(), resp.size(), 0);
        }
        else if (cmd == "SET" && parts.size() == 3)
        {
            store_.set(parts[1], parts[2]);
            auto resp = RESP::simpleString("OK");
            send(clientSocket, resp.c_str(), resp.size(), 0);
        }
        else if (cmd == "GET" && parts.size() == 2)
        {
            auto val = store_.get(parts[1]);
            std::string resp = val ? RESP::bulkString(*val) : RESP::nil();
            send(clientSocket, resp.c_str(), resp.size(), 0);
        }
        else if (cmd == "DEL" && parts.size() == 2)
        {
            bool deleted = store_.del(parts[1]);
            auto resp = RESP::integer(deleted ? 1 : 0);
            send(clientSocket, resp.c_str(), resp.size(), 0);
        }
        else if (cmd == "SHUTDOWN")
        {
            auto resp = RESP::simpleString("OK");
            send(clientSocket, resp.c_str(), resp.size(), 0);
            stop(); // trigger graceful shutdown
            close(clientSocket);
            break;
        }
        else
        {
            auto resp = RESP::error("Unknown or invalid command");
            send(clientSocket, resp.c_str(), resp.size(), 0);
        }
    }
}
