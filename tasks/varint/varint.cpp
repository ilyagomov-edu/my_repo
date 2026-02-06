#include "varint.h"

size_t DecodeVarint(const uint8_t* data, size_t size, uint64_t& result) {
    if (size == 0) {
        return 0;
    }

    uint64_t value = 0;
    size_t shift = 0;

    for (size_t i = 0; i < size && i < 10; ++i) {
        uint8_t byte = data[i];
        uint64_t part = static_cast<uint64_t>(byte & 0b01111111);

        if (shift >= 64) {
            return 0;
        }

        uint64_t shifted = part << shift;
        if ((shifted >> shift) != part) {
            return 0;
        }

        value = value | shifted;

        if ((byte & 0b10000000) == 0) {
            result = value;
            return i + 1;
        }

        shift += 7;
    }

    return 0;
}
