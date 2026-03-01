#pragma once

#include <utility>

template <typename F>
struct Defer {
    F f;
    explicit Defer(F f) : f(f) {
    }
    ~Defer() {
        f();
    }
};

enum class DeferHelper {};
template <typename F>
Defer<F> operator+(DeferHelper, F&& f) {
    return Defer<F>(std::forward<F>(f));
}

#define STR_CONCAT(a, b) _STR_CONCAT(a, b)
#define _STR_CONCAT(a, b) a##b
#define defer auto STR_CONCAT(_defer_, __LINE__) = DeferHelper() + [&]()