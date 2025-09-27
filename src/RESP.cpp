#include "RESP.hpp"
#include <sstream>

// --- Parsing ---
std::vector<std::string> RESP::parse(const std::string &input)
{
    std::vector<std::string> parts;

    if (input.empty() || input[0] != '*')
    {
        return parts; // Invalid format
    }

    std::istringstream ss(input);
    std::string line;

    // First line: *<count>
    std::getline(ss, line, '\r');
    ss.get(); // skip '\n'
    int count = std::stoi(line.substr(1));

    for (int i = 0; i < count; ++i)
    {
        // Each element starts with $
        std::getline(ss, line, '\r');
        ss.get(); // skip '\n'
        if (line[0] != '$')
            return {};

        int length = std::stoi(line.substr(1));
        if (length == -1)
        {
            parts.push_back(""); // treat nil as empty string for now
            continue;
        }

        // Read the bulk string
        std::string value(length, '\0');
        ss.read(&value[0], length);
        parts.push_back(value);

        // Skip \r\n after string
        ss.get();
        ss.get();
    }

    return parts;
}

// --- Encoding ---
std::string RESP::simpleString(const std::string &msg)
{
    return "+" + msg + "\r\n";
}

std::string RESP::error(const std::string &msg)
{
    return "-" + msg + "\r\n";
}

std::string RESP::integer(int value)
{
    return ":" + std::to_string(value) + "\r\n";
}

std::string RESP::bulkString(const std::string &msg)
{
    return "$" + std::to_string(msg.size()) + "\r\n" + msg + "\r\n";
}

std::string RESP::nil()
{
    return "$-1\r\n";
}
