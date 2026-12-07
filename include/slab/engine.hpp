#pragma once


#include <string>
#include <optional>
#include <cstddef>

class Engine{
    public:
        void set(const std::string& key, const std::string& value);
        std::optional<std::string> get(const std::string& key) const;
        bool erase(const std::string& key);
        bool contains(const std::string& key) const;
        std::size_t size() const;
        void clear();
};