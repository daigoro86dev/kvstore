#include "Server.hpp"

int main()
{
    Server server(6379); // Default Redis port
    server.start();
    return 0;
}
