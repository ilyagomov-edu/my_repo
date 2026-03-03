#include "search.h"

#include <algorithm>
#include <cctype>
#include <cmath>

std::vector<std::string_view> SearchIndex::Split(std::string_view text) {
    std::vector<std::string_view> words;

    const char *ptr = text.data();
    const size_t n = text.size();

    for (size_t i = 0; i < n;) {
        while (i < n && std::isalpha(static_cast<unsigned char>(ptr[i])) == 0) {
            ++i;
        }

        const size_t begin = i;
        while (i < n && std::isalpha(static_cast<unsigned char>(ptr[i])) != 0) {
            ++i;
        }

        if (begin < i) {
            words.emplace_back(ptr + begin, i - begin);
        }
    }

    return words;
}

std::string SearchIndex::ToLower(std::string_view text) {
    std::string result;
    result.reserve(text.size());

    for (unsigned char c : text) {
        result.push_back(static_cast<char>(std::tolower(c)));
    }

    return result;
}

size_t SearchIndex::Count(const Doc &doc, std::string_view word) {
    const auto it = std::lower_bound(doc.freq.begin(), doc.freq.end(), word,
                                     [](const auto &pair, std::string_view w) { return pair.first < w; });

    if (it == doc.freq.end() || it->first != word) {
        return 0;
    }

    return it->second;
}

void SearchIndex::Add(std::string_view document) {
    std::string lower = ToLower(document);
    if (Split(lower).empty()) {
        return;
    }

    const size_t doc_id = docs_.size();
    docs_.push_back(document);
    lower_.push_back(std::move(lower));
    const std::string_view lowered = lower_.back();

    std::vector<std::string_view> words = Split(lowered);
    std::sort(words.begin(), words.end());

    Doc doc;
    doc.words = words.size();

    for (size_t i = 0; i < words.size();) {
        size_t j = i + 1;
        while (j < words.size() && words[j] == words[i]) {
            ++j;
        }

        doc.freq.push_back({words[i], j - i});
        posts_.push_back({words[i], doc_id});
        i = j;
    }

    data_.push_back(std::move(doc));
    built_ = false;
}

void SearchIndex::Build() const {
    if (built_) {
        return;
    }

    idx_.clear();
    if (posts_.empty()) {
        built_ = true;
        return;
    }

    std::vector<Post> posts = posts_;
    std::sort(posts.begin(), posts.end(),
              [](const Post &a, const Post &b) { return a.w < b.w || (a.w == b.w && a.id < b.id); });

    for (size_t i = 0; i < posts.size();) {
        size_t j = i + 1;
        while (j < posts.size() && posts[j].w == posts[i].w) {
            ++j;
        }

        Entry entry{posts[i].w, {}};
        entry.docs.reserve(j - i);

        for (size_t k = i; k < j; ++k) {
            entry.docs.push_back(posts[k].id);
        }

        idx_.push_back(std::move(entry));
        i = j;
    }

    built_ = true;
}

std::vector<std::string_view> SearchIndex::Query(std::string_view query, size_t max_results) const {
    std::vector<std::string_view> out;
    if (!max_results || docs_.empty()) {
        return out;
    }

    std::string query_lower = ToLower(query);
    std::vector<std::string_view> q = Split(query_lower);
    if (q.empty()) {
        return out;
    }

    std::sort(q.begin(), q.end());
    q.erase(std::unique(q.begin(), q.end()), q.end());

    Build();
    if (idx_.empty()) {
        return out;
    }

    const size_t doc_count = docs_.size();
    if (score_.size() != doc_count) {
        score_.assign(doc_count, 0.0);
        seen_.assign(doc_count, 0);
        stamp_ = 1;
    }

    if (stamp_ == 0) {
        std::fill(seen_.begin(), seen_.end(), 0);
        stamp_ = 1;
    }

    std::vector<size_t> touched;

    for (std::string_view w : q) {
        const auto it =
            std::lower_bound(idx_.begin(), idx_.end(), w, [](const Entry &e, std::string_view x) { return e.w < x; });

        if (it == idx_.end() || it->w != w) {
            continue;
        }

        const double idf = std::log(static_cast<double>(doc_count) / static_cast<double>(it->docs.size()));
        if (idf == 0.0) {
            continue;
        }

        for (size_t id : it->docs) {
            const size_t c = Count(data_[id], w);
            if (c == 0) {
                continue;
            }

            if (seen_[id] != stamp_) {
                seen_[id] = stamp_;
                score_[id] = 0.0;
                touched.push_back(id);
            }

            score_[id] += (static_cast<double>(c) / static_cast<double>(data_[id].words)) * idf;
        }
    }

    ++stamp_;

    struct Item {
        size_t id;
        double score;
    };

    std::vector<Item> items;
    for (size_t id : touched) {
        if (score_[id] > 0.0) {
            items.push_back({id, score_[id]});
        }
    }

    std::sort(items.begin(), items.end(),
              [](const Item &a, const Item &b) { return a.score > b.score || (a.score == b.score && a.id < b.id); });

    for (size_t i = 0; i < items.size() && i < max_results; ++i) {
        out.push_back(docs_[items[i].id]);
    }

    return out;
}