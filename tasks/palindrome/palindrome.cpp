#include "palindrome.h"

bool IsPalindrome(const std::string& str) {
    size_t left = 0;
    size_t right = str.size();

    while (left < right && str[left] == ' ') {
        left++;
    }

    while (left < right && str[right - 1] == ' ') {
        right--;
    }

    while (left < right) {
        if (str[left] != str[right - 1]) {
            return false;
        }

        left++;
        right--;

        while (left < right && str[left] == ' ') {
            left++;
        }
        while (left < right && str[right - 1] == ' ') {
            right--;
        }
    }
    return true;
}