#include "lru_cache.h"

// Your code goes here

LRUCache::LRUCache(size_t capacity) {
    capacity_ = capacity;
}

size_t LRUCache::Size() const {
    return map_.size();
}

size_t LRUCache::Capacity() const {
    return capacity_;
}

void LRUCache::Clear() noexcept {
    pinned_.clear();
    normal_.clear();
    map_.clear();
}

std::optional<int> LRUCache::Get(const std::string& key) {
    auto it = map_.find(key);
    if (it == map_.end()) {
        return std::nullopt;
    }
    auto& entry = it->second;
    int value = entry.it->value;
    if (entry.list == &normal_) {
        normal_.splice(normal_.end(), normal_, entry.it);
    }
    return value;
}

bool LRUCache::Put(const std::string& key, int value) {
    if (capacity_ == 0) {
        return false;
    }
    auto it = map_.find(key);
    if (it != map_.end()) {
        it->second.it->value = value;
        if (it->second.list == &normal_) {
            normal_.splice(normal_.end(), normal_, it->second.it);
        }
        return false;
    }
    if (Size() == capacity_) {
        if (normal_.empty()) {
            return false;
        }
        map_.erase(normal_.front().key);
        normal_.pop_front();
    }
    normal_.push_back({key, value});
    map_[key] = {&normal_, std::prev(normal_.end())};
    return true;
}

bool LRUCache::Erase(const std::string& key) {
    auto it = map_.find(key);
    if (it == map_.end()) {
        return false;
    }
    it->second.list->erase(it->second.it);
    map_.erase(it);
    return true;
}

bool LRUCache::Pin(const std::string& key) {
    auto it = map_.find(key);
    if (it == map_.end() || it->second.list == &pinned_) {
        return false;
    }
    auto node = std::move(*it->second.it);
    normal_.erase(it->second.it);
    pinned_.push_back(std::move(node));
    it->second = {&pinned_, std::prev(pinned_.end())};
    return true;
}

bool LRUCache::Unpin(const std::string& key) {
    auto it = map_.find(key);
    if (it == map_.end() || it->second.list == &normal_) {
        return false;
    }
    auto node = std::move(*it->second.it);
    pinned_.erase(it->second.it);
    normal_.push_back(std::move(node));
    it->second = {&normal_, std::prev(normal_.end())};
    return true;
}

void LRUCache::Merge(LRUCache& other) {
    if (this == &other) {
        return;
    }
    for (auto& node : other.normal_) {
        if (map_.count(node.key)) {
            continue;
        }
        if (capacity_ == 0) {
            break;
        }
        if (Size() == capacity_) {
            if (normal_.empty()) {
                break;
            }
            map_.erase(normal_.front().key);
            normal_.pop_front();
        }
        normal_.push_back(node);
        map_[node.key] = {&normal_, std::prev(normal_.end())};
    }
    for (auto& node : other.pinned_) {
        if (map_.count(node.key)) {
            continue;
        }
        if (Size() == capacity_) {
            break;
        }
        pinned_.push_back(node);
        map_[node.key] = {&pinned_, std::prev(pinned_.end())};
    }
    other.Clear();
}
