#include "password.h"
#include <cctype>

bool ValidatePassword(const std::string& password) {
    int up = 0;
    int low = 0;
    int dig = 0;
    int other = 0;
    constexpr int SymbMin = 33;
    constexpr int SymbMax = 126;
    constexpr std::size_t MinLen = 8;
    constexpr std::size_t MaxLen = 14;
    if (password.size() >= MinLen && password.size() <= MaxLen) {
        for (int i = 0; i < password.size(); ++i) {
            if (!(static_cast<int>(password[i]) >= SymbMin && static_cast<int>(password[i]) <= SymbMax)) {
                return false;
            }
            if (std::isupper(password[i])) {
                up = 1;
            } else if (std::islower(password[i])) {
                low = 1;
            } else if (std::isdigit(password[i])) {
                dig = 1;
            } else {
                other = 1;
            }
        }
    }
    if (other + up + low + dig >= 3) {
        return true;
    } else {
        return false;
    }
}
