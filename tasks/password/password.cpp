#include "password.h"
#include <cctype>

bool ValidatePassword(const std::string& password) {
    int up = 0;
    int low = 0;
    int dig = 0;
    int other = 0;
    constexpr int symb_min = 33;
    constexpr int symb_max = 126;
    constexpr std::size_t min_len = 8;
    constexpr std::size_t max_len = 14;
    if (password.size() >= min_len && password.size() <= max_len) {
        for (int i = 0; i < password.size(); ++i) {
            if (!(static_cast<int>(password[i]) >= symb_min && static_cast<int>(password[i]) <= symb_max)) {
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
