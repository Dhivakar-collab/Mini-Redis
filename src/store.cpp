#include "../include/store.hpp"
#include <utility>

void Store::set(const std::string& key, std::string value) {
    hash_map.insert_or_assign(key, std::move(value));
}

std::optional<std::string> Store::get(const std::string& key) const {
    auto it = hash_map.find(key);
    if (it == hash_map.end()) return std::nullopt;
    return it->second;
}

bool Store::del(const std::string& key) {
    return hash_map.erase(key) == 1;
}

bool Store::exists(const std::string& key) const {
    return hash_map.find(key) != hash_map.end();
}

std::size_t Store::size() const {
    return hash_map.size();
}
