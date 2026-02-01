#include "password.h"
#include <cctype>

bool ValidatePassword(const std::string& password) {
    int up = 0, low = 0, dig = 0, other = 0;
    if (password.size() >= 8 && password.size() <= 14) {
        for (int i = 0; i < password.size(); ++i) {
            if (!(int(password[i]) >= 33 && int(password[i]) <= 126)) {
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
