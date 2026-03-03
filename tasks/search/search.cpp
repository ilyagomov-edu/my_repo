#include "search.h"
#include <algorithm>
#include <cctype>
#include <cmath>

std::vector<std::string_view> SearchIndex::Split(std::string_view s) {
    std::vector<std::string_view> w;
    const char* p = s.data();
    for (size_t i = 0, n = s.size(); i < n;) {
        while (i < n && !std::isalpha((unsigned char)p[i]))
            ++i;
        size_t b = i;
        while (i < n && std::isalpha((unsigned char)p[i]))
            ++i;
        if (b < i)
            w.emplace_back(p + b, i - b);
    }
    return w;
}

std::string SearchIndex::Lower(std::string_view s) {
    std::string r;
    r.reserve(s.size());
    for (unsigned char c : s)
        r.push_back((char)std::tolower(c));
    return r;
}

size_t SearchIndex::Cnt(const Doc& d, std::string_view w) {
    auto it =
        std::lower_bound(d.freq.begin(), d.freq.end(), w, [](auto& a, std::string_view b) { return a.first < b; });
    return (it != d.freq.end() && it->first == w) ? it->second : 0;
}

void SearchIndex::Add(std::string_view document) {
    std::string low = Lower(document);
    if (Split(low).empty())
        return;

    size_t id = docs_.size();
    docs_.push_back(document);
    lower_.push_back(std::move(low));
    std::string_view s = lower_.back();

    auto w = Split(s);
    std::sort(w.begin(), w.end());

    Doc d;
    d.words = w.size();
    for (size_t i = 0; i < w.size();) {
        size_t j = i + 1;
        while (j < w.size() && w[j] == w[i])
            ++j;
        d.freq.push_back({w[i], j - i});
        posts_.push_back({w[i], id});
        i = j;
    }
    data_.push_back(std::move(d));
    built_ = false;
}

void SearchIndex::Build() const {
    if (built_)
        return;
    idx_.clear();
    if (posts_.empty()) {
        built_ = true;
        return;
    }

    auto p = posts_;
    std::sort(p.begin(), p.end(),
              [](const Post& a, const Post& b) { return a.w < b.w || (a.w == b.w && a.id < b.id); });

    for (size_t i = 0; i < p.size();) {
        size_t j = i + 1;
        while (j < p.size() && p[j].w == p[i].w)
            ++j;
        Entry e{p[i].w, {}};
        e.docs.reserve(j - i);
        for (size_t k = i; k < j; ++k)
            e.docs.push_back(p[k].id);
        idx_.push_back(std::move(e));
        i = j;
    }
    built_ = true;
}

std::vector<std::string_view> SearchIndex::Query(std::string_view query, size_t max_results) const {
    std::vector<std::string_view> out;
    if (!max_results || docs_.empty())
        return out;

    auto q = Split(Lower(query));
    if (q.empty())
        return out;
    std::sort(q.begin(), q.end());
    q.erase(std::unique(q.begin(), q.end()), q.end());

    Build();
    if (idx_.empty())
        return out;

    size_t N = docs_.size();
    if (score_.size() != N) {
        score_.assign(N, 0.0);
        seen_.assign(N, 0);
        stamp_ = 1;
    }
    if (!stamp_) {
        std::fill(seen_.begin(), seen_.end(), 0);
        stamp_ = 1;
    }

    std::vector<size_t> touched;
    for (auto w : q) {
        auto it =
            std::lower_bound(idx_.begin(), idx_.end(), w, [](const Entry& e, std::string_view x) { return e.w < x; });
        if (it == idx_.end() || it->w != w)
            continue;

        double idf = std::log((double)N / (double)it->docs.size());
        if (idf == 0.0)
            continue;

        for (size_t id : it->docs) {
            size_t c = Cnt(data_[id], w);
            if (!c)
                continue;
            if (seen_[id] != stamp_) {
                seen_[id] = stamp_;
                score_[id] = 0.0;
                touched.push_back(id);
            }
            score_[id] += ((double)c / (double)data_[id].words) * idf;
        }
    }
    ++stamp_;

    struct Item {
        size_t id;
        double s;
    };
    std::vector<Item> items;
    for (size_t id : touched)
        if (score_[id] > 0.0)
            items.push_back({id, score_[id]});

    std::sort(items.begin(), items.end(),
              [](const Item& a, const Item& b) { return a.s > b.s || (a.s == b.s && a.id < b.id); });

    for (size_t i = 0; i < items.size() && i < max_results; ++i)
        out.push_back(docs_[items[i].id]);
    return out;
}