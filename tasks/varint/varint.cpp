#include "varint.h"

size_t DecodeVarint(const uint8_t* data, size_t size, uint64_t& result) {
    constexpr size_t MaxBytes = 10;
    constexpr uint64_t MaskForData = 0b01111111;
    constexpr size_t MaxShift = 64;
    constexpr uint8_t MaskForLastByte = 0b10000000;
    constexpr size_t ShiftToNextPart = 7;

    if (size == 0) {
        return 0;
    }

    uint64_t value = 0;
    size_t shift = 0;

    for (size_t i = 0; i < size && i < MaxBytes; ++i) {
        uint8_t byte = data[i];
        uint64_t part = static_cast<uint64_t>(byte & MaskForData);

        if (shift >= MaxShift) {
            return 0;
        }

        uint64_t shifted = part << shift;
        if ((shifted >> shift) != part) {
            return 0;
        }

        value = value | shifted;

        if ((byte & MaskForLastByte) == 0) {
            result = value;
            return i + 1;
        }

        shift += ShiftToNextPart;
    }

    return 0;
}
