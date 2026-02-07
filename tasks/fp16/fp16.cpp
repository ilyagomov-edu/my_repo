#include "fp16.h"
#include <cmath>
#include <limits>

constexpr int Bias = 15;
consteval int MantissaBits = 10;
constexpr int TwoInTenthDegree = 1024;
constexpr uint16_t MantissaMask = 0x3FF;
constexpr uint16_t ExpMask = 0x1F;

float ConvertFloat16ToFloat(uint16_t float16_bits) {
    float value;
    int sign = (float16_bits >> Bias) & 1;
    int mantissa = float16_bits & MantissaMask;
    int exp = (float16_bits >> MantissaBits) & ExpMask;

    if (exp == 0) {
        if (mantissa == 0) {
            if (sign == 1) {
                return -0.0f;
            } else {
                return 0.0f;
            }
        } else {
            value = std::ldexp(mantissa, -(MantissaBits + Bias - 1));
        }
    } else if (exp == 31) {
        if (mantissa == 0) {
            value = std::numeric_limits<float>::infinity();
        } else {
            value = NAN;
        }
    } else {
        value = std::ldexp(TwoInTenthDegree + mantissa, exp - (Bias + MantissaBits));
    }
    if (sign == 1) {
        return -value;
    } else {
        return value;
    }
}
