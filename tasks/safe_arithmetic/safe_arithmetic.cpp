#include "safe_arithmetic.h"

#include <limits>

bool SafeAdd(int64_t a, int64_t b, int64_t& result) {
    if (b > 0 && a > std::numeric_limits<int64_t>::max() - b) {
        return false;
    }
    if (b < 0 && a < std::numeric_limits<int64_t>::min() - b) {
        return false;
    }
    result = a + b;
    return true;
}

bool SafeSubtract(int64_t a, int64_t b, int64_t& result) {
    if (b < 0 && a > std::numeric_limits<int64_t>::max() + b) {
        return false;
    }
    if (b > 0 && a < std::numeric_limits<int64_t>::min() + b) {
        return false;
    }
    result = a - b;
    return true;
}

bool SafeMultiply(int64_t a, int64_t b, int64_t& result) {
    if (a == -1 && b == std::numeric_limits<int64_t>::min()) {
        return false;
    }
    if (b == -1 && a == std::numeric_limits<int64_t>::min()) {
        return false;
    }

    if (a > 0) {
        if (b > 0) {
            if (a > std::numeric_limits<int64_t>::max() / b) {
                return false;
            }
        } else {
            if (b < std::numeric_limits<int64_t>::min() / a) {
                return false;
            }
        }
    } else {
        if (b > 0) {
            if (a < std::numeric_limits<int64_t>::min() / b) {
                return false;
            }
        } else {
            if (a != 0 && b < std::numeric_limits<int64_t>::max() / a) {
                return false;
            }
        }
    }

    result = a * b;
    return true;
}

bool SafeDivide(int64_t a, int64_t b, int64_t& result) {
    if (b == 0) {
        return false;
    }
    if (a == std::numeric_limits<int64_t>::min() && b == -1) {
        return false;
    }
    result = a / b;
    return true;
}
