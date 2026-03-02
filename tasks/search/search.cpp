#include "search.h"
#include <algorithm>
#include <cmath>
#include <cctype>
#include <unordered_set>

std::vector<std::string> SearchIndex::Split(std::string_view text) {
    std::vector<std::string> words;
    std::string current;

    for (char c : text) {
        if (isalpha(static_cast<unsigned char>(c))) {
            current += static_cast<char>(tolower(c));
        } else {
            if (!current.empty()) {
                words.push_back(current);
                current.clear();
            }
        }
    }

    if (!current.empty()) {
        words.push_back(current);
    }

    return words;
}

void SearchIndex::Add(std::string_view document) {
    auto words = Split(document);
    if (words.empty()) {
        return;
    }

    size_t doc_id = documents_.size();
    documents_.push_back(document);

    DocumentData data;
    data.word_count = words.size();

    for (const auto& w : words) {
        data.freq[w]++;
    }

    docs_data_.push_back(std::move(data));

    for (const auto& [word, _] : docs_data_.back().freq) {
        index_[word].push_back(doc_id);
    }
}

std::vector<std::string_view> SearchIndex::Query(std::string_view query, size_t max_results) const {

    std::vector<std::string_view> result;

    if (documents_.empty()) {
        return result;
    }

    auto words = Split(query);
    std::unordered_set<std::string> unique(words.begin(), words.end());
    size_t N = documents_.size();
    std::unordered_map<size_t, double> relevance;

    for (const auto& word : unique) {
        auto it = index_.find(word);
        if (it == index_.end()) {
            continue;
        }

        const auto& docs = it->second;
        size_t df = docs.size();

        double rarity = log(static_cast<double>(N) / df);
        if (rarity == 0.0) {
            continue;
        }

        for (size_t doc_id : docs) {
            const auto& doc = docs_data_[doc_id];

            auto f = doc.freq.find(word);
            if (f == doc.freq.end()) {
                continue;
            }

            double word_freq = static_cast<double>(f->second) / static_cast<double>(doc.word_count);
            relevance[doc_id] += word_freq * rarity;
        }
    }

    struct Item {
        size_t id;
        double score;
    };

    std::vector<Item> items;
    for (auto [id, score] : relevance) {
        if (score > 0) {
            items.push_back({id, score});
        }
    }

    std::sort(items.begin(), items.end(), [](const Item& a, const Item& b) {
        if (a.score != b.score) {
            return a.score > b.score;
        } else {
            return a.id < b.id;
        }
    });

    for (size_t i = 0; i < items.size() && i < max_results; ++i) {
        result.push_back(documents_[items[i].id]);
    }

    return result;
}