#include "palindrome.h"

bool IsPalindrome(const std::string& str) {
    int left = 0;
    size_t right = str.size() - 1;

    while (left < right && str[left] == ' ') {
        left++;
    }

    while (left < right && str[right] == ' ') {
        right--;
    }

    while (left < right) {
        if (str[left] != str[right]) {
            return false;
        }
            
        left++;
        right--;

        while (left < right && str[left] == ' ') {
            left++;
        }
        while (left < right && str[right] == ' ') {
            right--;
        }
    }
    return true;
}