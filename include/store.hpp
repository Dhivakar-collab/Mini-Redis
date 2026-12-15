#pragma once

#include <string>
#include <unordered_map>
#include <optional>
#include <cstddef>

class Store {
private:
    std::unordered_map<std::string, std::string> hash_map;

public:
    void set(const std::string& key, std::string value);

    std::optional<std::string> get(const std::string& key) const;

    bool del(const std::string& key);

    bool exists(const std::string& key) const;

    std::size_t size() const;
};