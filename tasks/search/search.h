#pragma once

#include <string>
#include <string_view>
#include <vector>
#include <unordered_map>

class SearchIndex {
public:
    void Add(std::string_view document);
    std::vector<std::string_view> Query(std::string_view query, size_t max_results) const;

private:
    struct DocumentData {
        size_t word_count = 0;
        std::unordered_map<std::string, size_t> freq;
    };

    static std::vector<std::string> Split(std::string_view text);

    std::vector<std::string_view> documents_;
    std::vector<DocumentData> docs_data_;
    std::unordered_map<std::string, std::vector<size_t>> index_;
};