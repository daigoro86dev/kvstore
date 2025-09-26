#include <iostream>
#include <sstream>
#include "KeyValueStore.hpp"

int main()
{
    KeyValueStore kv;
    std::string line;

    std::cout << "KVStore (type EXIT to quit)" << std::endl;

    while (true)
    {
        std::cout << "> ";
        if (!std::getline(std::cin, line))
            break;

        std::istringstream iss(line);
        std::string cmd;
        iss >> cmd;

        if (cmd == "EXIT")
        {
            break;
        }
        else if (cmd == "SET")
        {
            std::string key, value;
            iss >> key >> value;
            kv.set(key, value);
            std::cout << "OK" << std::endl;
        }
        else if (cmd == "GET")
        {
            std::string key;
            iss >> key;
            auto val = kv.get(key);
            if (val)
            {
                std::cout << *val << std::endl;
            }
            else
            {
                std::cout << "(nil)" << std::endl;
            }
        }
        else if (cmd == "DEL")
        {
            std::string key;
            iss >> key;
            if (kv.del(key))
            {
                std::cout << "(deleted)" << std::endl;
            }
            else
            {
                std::cout << "(not found)" << std::endl;
            }
        }
        else
        {
            std::cout << "Unknown command: " << cmd << std::endl;
        }
    }

    return 0;
}
