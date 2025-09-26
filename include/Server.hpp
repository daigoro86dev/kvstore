#ifndef SERVER_HPP
#define SERVER_HPP

#include "KeyValueStore.hpp"
#include <string>

/**
 * A simple TCP server that accepts client connections
 * and allows them to issue commands to interact with
 * an in-memory key-value store.
 */
class Server
{
public:
    // Construct the server, binding it to the given port
    Server(int port);

    // Start listening for incoming connections
    void start();

private:
    int port_;            // The TCP port this server listens on
    KeyValueStore store_; // Shared in-memory key-value database

    // Handle a single client connection (runs in its own thread)
    void handleClient(int clientSocket);
};

#endif // SERVER_HPP
