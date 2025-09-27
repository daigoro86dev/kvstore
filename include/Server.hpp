#ifndef SERVER_HPP
#define SERVER_HPP

#include "KeyValueStore.hpp"
#include <atomic>

class Server
{
public:
    Server(int port);
    void start();
    void stop(); // Graceful shutdown trigger

private:
    int port_;
    int server_fd_;
    std::atomic<bool> running_{true};
    KeyValueStore store_;

    void handleClient(int clientSocket);
};

#endif // SERVER_HPP
