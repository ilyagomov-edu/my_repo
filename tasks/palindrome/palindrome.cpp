#include "palindrome.h"

bool IsPalindrome(const std::string& str) {
    size_t left = 0;
    size_t right = str.size();
    if (left == right) {
        return true;
    }

    while (left < right) {
        while (left < right && str[left] == ' ') {
            left++;
        }

        while (left < right && str[right - 1] == ' ') {
            right--;
        }
        if (left < right && str[left] != str[right - 1]) {
            return false;
        }

        left++;
        right--;
    }
    return true;
}