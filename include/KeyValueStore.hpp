#ifndef KEYVALUESTORE_HPP
#define KEYVALUESTORE_HPP

#include <string>
#include <unordered_map>
#include <optional>

class KeyValueStore
{
public:
    // Set a key to a value
    void set(const std::string &key, const std::string &value);

    // Get a value by key (returns std::nullopt if not found)
    std::optional<std::string> get(const std::string &key) const;

    // Delete a key (returns true if key was found and deleted)
    bool del(const std::string &key);

private:
    std::unordered_map<std::string, std::string> store_;
};

#endif // KEYVALUESTORE_HPP