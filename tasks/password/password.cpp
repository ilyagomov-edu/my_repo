#include "password.h"
#include <cctype>

bool ValidatePassword(const std::string& password) {
    constexpr char SYMB_MIN = 33;
    constexpr char SYMB_MAX = 126;
    constexpr std::size_t MIN_LEN = 8;
    constexpr std::size_t MAX_LEN = 14;

    if (password.size() < MIN_LEN || password.size() > MAX_LEN) {
        return false;
    }

    int up = 0, low = 0, dig = 0, other = 0;

    for (size_t i = 0; i < password.size(); ++i) {
        char symb = static_cast<char>(password[i]);

        if (symb < SYMB_MIN || symb > SYMB_MAX) {
            return false;
        }

        if (std::isupper(symb)) {
            up = 1;
        } else if (std::islower(symb)) {
            low = 1;
        } else if (std::isdigit(symb)) {
            dig = 1;
        } else {
            other = 1;
        }
    }

    return (up + low + dig + other) >= 3;
}