#include "Server.hpp"
#include <iostream>
#include <sstream>
#include <thread>
#include <vector>
#include <optional>
#include <cstring>
#include <unistd.h>    // For read(), write(), close()
#include <arpa/inet.h> // For sockaddr_in, socket functions

/**
 * Constructor: store the port number.
 */
Server::Server(int port) : port_(port) {}

/**
 * Start the server:
 * - Create a socket
 * - Bind it to the given port
 * - Listen for connections
 * - Accept clients and handle them in separate threads
 */
void Server::start()
{
    // Create a TCP socket (IPv4, stream-oriented, TCP protocol)
    int server_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (server_fd == -1)
    {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    // Define the server address (0.0.0.0:port)
    sockaddr_in address{};
    address.sin_family = AF_INET;         // IPv4
    address.sin_addr.s_addr = INADDR_ANY; // Bind to all available interfaces
    address.sin_port = htons(port_);      // Convert port to network byte order

    // Bind the socket to the specified address and port
    if (bind(server_fd, (struct sockaddr *)&address, sizeof(address)) < 0)
    {
        perror("bind failed");
        close(server_fd);
        exit(EXIT_FAILURE);
    }

    // Start listening (max backlog = 5 connections)
    if (listen(server_fd, 5) < 0)
    {
        perror("listen failed");
        close(server_fd);
        exit(EXIT_FAILURE);
    }

    std::cout << "Server started on port " << port_ << std::endl;

    // Main accept loop: wait for client connections
    while (true)
    {
        int clientSocket = accept(server_fd, nullptr, nullptr);
        if (clientSocket < 0)
        {
            perror("accept failed");
            continue; // Keep running even if accept fails once
        }

        // Launch a new thread to handle this client independently
        std::thread(&Server::handleClient, this, clientSocket).detach();
    }
}

/**
 * Handle an individual client connection.
 * This runs in its own thread so multiple clients
 * can be served simultaneously.
 */
void Server::handleClient(int clientSocket)
{
    char buffer[1024] = {0};

    // Send a welcome message to the client
    send(clientSocket, "Welcome to KVStore!\n", 20, 0);

    while (true)
    {
        // Clear the buffer before reading
        memset(buffer, 0, sizeof(buffer));

        // Read data from the client
        ssize_t bytesRead = read(clientSocket, buffer, sizeof(buffer) - 1);
        if (bytesRead <= 0)
        {
            // If read fails or client disconnects, close socket and exit loop
            close(clientSocket);
            break;
        }

        // Convert input into a string for easier parsing
        std::string input(buffer);

        // Split input into tokens (command + arguments)
        std::istringstream iss(input);
        std::string cmd;
        iss >> cmd;

        // Handle commands
        if (cmd == "EXIT")
        {
            send(clientSocket, "Goodbye!\n", 9, 0);
            close(clientSocket);
            break;
        }
        else if (cmd == "SET")
        {
            std::string key, value;
            iss >> key >> value;
            store_.set(key, value);
            send(clientSocket, "OK\n", 3, 0);
        }
        else if (cmd == "GET")
        {
            std::string key;
            iss >> key;
            auto val = store_.get(key);
            if (val)
            {
                // Append newline so client output looks nicer
                std::string response = *val + "\n";
                send(clientSocket, response.c_str(), response.size(), 0);
            }
            else
            {
                send(clientSocket, "(nil)\n", 6, 0);
            }
        }
        else if (cmd == "DEL")
        {
            std::string key;
            iss >> key;
            if (store_.del(key))
            {
                send(clientSocket, "(deleted)\n", 10, 0);
            }
            else
            {
                send(clientSocket, "(not found)\n", 12, 0);
            }
        }
        else
        {
            // Handle unknown commands
            send(clientSocket, "Unknown command\n", 16, 0);
        }
    }
}
