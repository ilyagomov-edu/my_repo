#pragma once

#include <cstddef>
#include <cstdint>
#include <deque>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

class SearchIndex {
public:
    void Add(std::string_view document);
    std::vector<std::string_view> Query(std::string_view query, size_t max_results) const;

private:
    struct Doc {
        size_t words = 0;
        std::vector<std::pair<std::string_view, size_t>> freq;
    };

    struct Post {
        std::string_view w;
        size_t id;
    };

    struct Entry {
        std::string_view w;
        std::vector<size_t> docs;
    };

    static std::vector<std::string_view> Split(std::string_view text);
    static std::string ToLower(std::string_view text);
    static size_t Count(const Doc &doc, std::string_view word);
    void Build() const;
    std::vector<std::string_view> docs_;
    std::deque<std::string> lower_;
    std::vector<Doc> data_;
    mutable bool built_ = false;
    mutable std::vector<Post> posts_;
    mutable std::vector<Entry> idx_;
    mutable std::vector<double> score_;
    mutable std::vector<uint32_t> seen_;
    mutable uint32_t stamp_ = 1;
};