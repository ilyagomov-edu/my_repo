#include "password.h"
#include <cctype>

bool ValidatePassword(const std::string& password) {
    constexpr char SymbMin = 33;
    constexpr char SymbMax = 126;
    constexpr std::size_t MinLen = 8;
    constexpr std::size_t MaxLen = 14;

    if (password.size() < MinLen || password.size() > MaxLen) {
        return false;
    }

    int up = 0;
    int low = 0;
    int dig = 0;
    int other = 0;

    for (size_t i = 0; i < password.size(); ++i) {
        char symb = static_cast<char>(password[i]);

        if (symb < SymbMin || symb > SymbMax) {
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