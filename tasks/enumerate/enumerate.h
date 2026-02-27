#pragma once

#include <iterator>

template <typename Iterator>
class IteratorRange {
private:
    Iterator begin_;
    Iterator end_;

public:
    IteratorRange(Iterator begin, Iterator end) : begin_(begin), end_(end) {
    }

    Iterator begin() const {  // NOLINT
        return begin_;
    }

    Iterator end() const {  // NOLINT
        return end_;
    }
};

template <typename Iterator>
class EnumerateIterator {
private:
    Iterator current_;
    size_t index_;

public:
    EnumerateIterator(Iterator it, size_t index) : current_(it), index_(index) {
    }

    auto operator*() {
        return std::pair<size_t, decltype(*current_)>(index_, *current_);
    }

    EnumerateIterator& operator++() {
        ++current_;
        ++index_;
        return *this;
    }

    bool operator!=(const EnumerateIterator& other) const {
        return current_ != other.current_;
    }
};

template <typename Container>
auto Enumerate(Container& container) {
    return IteratorRange(EnumerateIterator<decltype(container.begin())>(container.begin(), 0),
                         EnumerateIterator<decltype(container.end())>(container.end(), 0));
}