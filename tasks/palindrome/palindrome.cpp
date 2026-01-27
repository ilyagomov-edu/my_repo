#include "palindrome.h"

bool IsPalindrome(const std::string& str) {
    int right = str.size() - 1, left = 0;

    while (left < right && str[right] == ' ')
        right++;

    while (left < right && str[left] == ' ')
        left++;

    while (left < right) {
        if (str[left] != str[right])
            return false;

        right--;
        left++;

        while (left < right && str[right] == ' ')
            right++;

        while (left < right && str[left] == ' ')
            left++;
    }
    return true;
}
