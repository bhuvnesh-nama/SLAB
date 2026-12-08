#pragma 2

#include <cstddef>
#include <optional>
#include <string>
#include <utility>
#include <vector>

class HashTable{
    public:
        explicit HashTable(std::size_t capacity = 16);

        void set(const std::string& key, const std::string& value);
        std::optional<std::string> get(const std::string& key) const;
        bool erase(const std::string& key);
        bool contains(const std::string& key) const;
        std::size_t size() const;
        void clear();

    private:
        using Entry = std::pair<std::string, std::string>;
        static constexpr float max_load_factor_ = 0.75F;
        std::vector<std::vector<Entry>> buckets_;
        std::size_t size_{0};
        std::size_t bucketIndex(const std::string& key) const;
        void rehash();
};