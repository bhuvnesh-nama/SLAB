#include "slab/hash_table.hpp"

#include <functional>
#include <stdexcept>

HashTable::HashTable(std::size_t capacity)
    : buckets_(capacity == 0 ? 1 : capacity) {
}

std::size_t HashTable::bucketIndex(const std::string& key) const {
    const std::size_t hash = std::hash<std::string>{}(key);
    return hash % buckets_.size();
}

void HashTable::set(const std::string& key, const std::string& value) {
    const std::size_t index = bucketIndex(key);

    for (Entry& entry : buckets_[index]) {
        if (entry.first == key) {
            entry.second = value;
            return;
        }
    }

    buckets_[index].emplace_back(key, value);
    ++size_;

    const float load_factor =
        static_cast<float>(size_) / static_cast<float>(buckets_.size());

    if (load_factor > max_load_factor_) {
        rehash();
    }
}

std::optional<std::string> HashTable::get(const std::string& key) const {
    const std::size_t index = bucketIndex(key);

    for (const Entry& entry : buckets_[index]) {
        if (entry.first == key) {
            return entry.second;
        }
    }

    return std::nullopt;
}

bool HashTable::erase(const std::string& key) {
    const std::size_t index = bucketIndex(key);
    auto& bucket = buckets_[index];

    for (auto it = bucket.begin(); it != bucket.end(); ++it) {
        if (it->first == key) {
            bucket.erase(it);
            --size_;
            return true;
        }
    }

    return false;
}

bool HashTable::contains(const std::string& key) const {
    const std::size_t index = bucketIndex(key);

    for (const Entry& entry : buckets_[index]) {
        if (entry.first == key) {
            return true;
        }
    }

    return false;
}

std::size_t HashTable::size() const {
    return size_;
}

void HashTable::clear() {
    for (auto& bucket : buckets_) {
        bucket.clear();
    }

    size_ = 0;
}

void HashTable::rehash() {
    const std::size_t new_capacity = buckets_.size() * 2;

    std::vector<std::vector<Entry>> new_buckets(new_capacity);

    for (const auto& bucket : buckets_) {
        for (const Entry& entry : bucket) {
            const std::size_t new_index =
                std::hash<std::string>{}(entry.first) % new_capacity;

            new_buckets[new_index].push_back(entry);
        }
    }

    buckets_.swap(new_buckets);
}
