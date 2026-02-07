#include "bitops.h"

uint64_t SwapBytes(uint64_t value) {
    uint64_t byte1 = ((value & 0x00000000000000FF) << 56);
    uint64_t byte2 = ((value & 0x000000000000FF00) << 40);
    uint64_t byte3 = ((value & 0x0000000000FF0000) << 24);
    uint64_t byte4 = ((value & 0x00000000FF000000) << 8);
    uint64_t byte5 = ((value & 0x000000FF00000000) >> 8);
    uint64_t byte6 = ((value & 0x0000FF0000000000) >> 24);
    uint64_t byte7 = ((value & 0x00FF000000000000) >> 40);
    uint64_t byte8 = ((value & 0xFF00000000000000) >> 56);
    return byte1 | byte2 | byte3 | byte4 | byte5 | byte6 | byte7 | byte8;
}

uint64_t ReverseBits(uint64_t value) {
    uint64_t res = 0;
    for (int i = 0; i < 64; ++i) {
        res = (res << 1) | (value & 1);
        value = value >> 1;
    }
    return res;
}

uint64_t ReverseBitsInBytes(uint64_t value) {
    uint64_t res = 0;
    for (int i = 0; i < 8; ++i) {
        uint64_t res_byte = 0;
        uint64_t cur_byte = (value >> (i * 8)) & 0xFF;
        for (int j = 0; j < 8; ++j) {
            res_byte = (res_byte << 1) | (cur_byte & 1);
            cur_byte = cur_byte >> 1;
        }
        res = res | (res_byte << (i * 8));
    }
    return res;
}

uint64_t SetBits(uint64_t value, uint64_t offset, uint64_t count, uint64_t bits) {
    if (count == 0) {
        return value;
    }
    if (count >= 64) {
        return bits;
    }

    offset %= 64;

    uint64_t mask = ((uint64_t(1) << count) - 1) << offset;
    value = value & (~mask);
    value = value | ((bits << offset) & mask);
    return value;
}

uint64_t ExtractBits(uint64_t value, uint64_t offset, uint64_t count) {
    if (count == 0) {
        return 0;
    }
    if (count >= 64) {
        return value >> offset;
    }
    offset %= 64;
    uint64_t mask = (uint64_t(1) << count) - 1;
    return (value >> offset) & mask;
}

uint32_t CountSetBits(uint64_t value) {
    uint32_t count = 0;
    while (value != 0) {
        value = value & (value - 1);
        count++;
    }
    return count;
}

uint32_t CountTrailingZeros(uint64_t value) {
    uint32_t count = 0;
    if (value == 0) {
        return 64;
    }
    while ((value & 1) == 0) {
        count++;
        value = value >> 1;
    }

    return count;
}

uint32_t CountLeadingZeros(uint64_t value) {
    uint32_t count = 0;
    if (value == 0) {
        return 64;
    }

    for (int i = 63; i >= 0; --i) {
        if ((value >> i) & 1) {
            break;
        }
        count++;
    }
    return count;
}

uint64_t RotateLeft(uint64_t value, uint32_t shift) {
    shift = shift % 64;
    return (value << shift) | (value >> (64 - shift));
}

uint64_t RotateRight(uint64_t value, uint32_t shift) {
    shift = shift % 64;
    return (value >> shift) | (value << (64 - shift));
}

bool IsPowerOfTwo(uint64_t value) {
    return (value != 0) && ((value - 1) & value) == 0;
}

uint64_t RoundUpToPowerOfTwo(uint64_t value) {
    if (value == 0) {
        return 1;
    }
    while (!((value != 0) && ((value - 1) & value) == 0)) {
        value += 1;
    }
    return value;
}

uint64_t AlignDown(uint64_t value, uint64_t alignment) {
    return value & (~(alignment - 1));
}

uint64_t AlignUp(uint64_t value, uint64_t alignment) {
    return (value + (alignment - 1)) & (~(alignment - 1));
}
