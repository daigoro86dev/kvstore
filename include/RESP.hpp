#ifndef RESP_HPP
#define RESP_HPP

#include <string>
#include <vector>

// RESP Parser & Encoder
namespace RESP
{
    // Parse a RESP array command (e.g., *2\r\n$3\r\nGET\r\n$3\r\nfoo\r\n)
    std::vector<std::string> parse(const std::string &input);

    // Encode different response types
    std::string simpleString(const std::string &msg);
    std::string error(const std::string &msg);
    std::string integer(int value);
    std::string bulkString(const std::string &msg);
    std::string nil();
}

#endif // RESP_HPP
