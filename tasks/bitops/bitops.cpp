#include "bitops.h"

constexpr int BitsInValue = 64;
constexpr int BitsInByte = 8;
constexpr int ShiftByte1 = 56;
constexpr int ShiftByte2 = 40;
constexpr int ShiftByte3 = 24;
constexpr int ShiftByte4 = 8;
constexpr int ShiftByte5 = 8;
constexpr int ShiftByte6 = 24;
constexpr int ShiftByte7 = 40;
constexpr int ShiftByte8 = 56;
constexpr int Two = 2;
constexpr int Four = 4;
constexpr int Eight = 8;
constexpr int SixTeen = 16;
constexpr int ThirtyTwo = 32;
constexpr uint64_t ByteMask1 = 0x00000000000000FF;
constexpr uint64_t ByteMask2 = 0x000000000000FF00;
constexpr uint64_t ByteMask3 = 0x0000000000FF0000;
constexpr uint64_t ByteMask4 = 0x00000000FF000000;
constexpr uint64_t ByteMask5 = 0x000000FF00000000;
constexpr uint64_t ByteMask6 = 0x0000FF0000000000;
constexpr uint64_t ByteMask7 = 0x00FF000000000000;
constexpr uint64_t ByteMask8 = 0xFF00000000000000;
constexpr uint64_t LastByteMask = 0xFF;

uint64_t SwapBytes(uint64_t value) {
    uint64_t byte1 = ((value & ByteMask1) << ShiftByte1);
    uint64_t byte2 = ((value & ByteMask2) << ShiftByte2);
    uint64_t byte3 = ((value & ByteMask3) << ShiftByte3);
    uint64_t byte4 = ((value & ByteMask4) << ShiftByte4);
    uint64_t byte5 = ((value & ByteMask5) >> ShiftByte5);
    uint64_t byte6 = ((value & ByteMask6) >> ShiftByte6);
    uint64_t byte7 = ((value & ByteMask7) >> ShiftByte7);
    uint64_t byte8 = ((value & ByteMask8) >> ShiftByte8);
    return byte1 | byte2 | byte3 | byte4 | byte5 | byte6 | byte7 | byte8;
}

uint64_t ReverseBits(uint64_t value) {
    uint64_t res = 0;
    for (int i = 0; i < BitsInValue; ++i) {
        res = (res << 1) | (value & 1);
        value = value >> 1;
    }
    return res;
}

uint64_t ReverseBitsInBytes(uint64_t value) {
    uint64_t res = 0;
    for (int i = 0; i < BitsInByte; ++i) {
        uint64_t res_byte = 0;
        uint64_t cur_byte = (value >> (i * BitsInByte)) & LastByteMask;
        for (int j = 0; j < BitsInByte; ++j) {
            res_byte = (res_byte << 1) | (cur_byte & 1);
            cur_byte = cur_byte >> 1;
        }
        res = res | (res_byte << (i * BitsInByte));
    }
    return res;
}

uint64_t SetBits(uint64_t value, uint64_t offset, uint64_t count, uint64_t bits) {
    if (count == 0) {
        return value;
    }
    if (count >= BitsInValue) {
        return bits;
    }

    offset %= BitsInValue;

    if (offset + count > BitsInValue) {
        count = BitsInValue - offset;
    }

    uint64_t mask = ((static_cast<uint64_t>(1) << count) - 1) << offset;
    value = value & (~mask);
    value = value | ((bits << offset) & mask);
    return value;
}

uint64_t ExtractBits(uint64_t value, uint64_t offset, uint64_t count) {
    if (count == 0) {
        return 0;
    }
    offset %= BitsInValue;
    if (count >= BitsInValue) {
        return value >> offset;
    }

    uint64_t mask = (static_cast<uint64_t>(1) << count) - 1;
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
        return BitsInValue;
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
        return BitsInValue;
    }

    for (int i = BitsInValue - 1; i >= 0; --i) {
        if ((value >> i) & 1) {
            break;
        }
        count++;
    }
    return count;
}

uint64_t RotateLeft(uint64_t value, uint32_t shift) {
    shift %= BitsInValue;
    if (shift == 0) {
        return value;
    }
    return (value << shift) | (value >> (BitsInValue - shift));
}

uint64_t RotateRight(uint64_t value, uint32_t shift) {
    shift %= BitsInValue;
    if (shift == 0) {
        return value;
    }
    return (value >> shift) | (value << (BitsInValue - shift));
}

bool IsPowerOfTwo(uint64_t value) {
    return (value != 0) && ((value - 1) & value) == 0;
}

uint64_t RoundUpToPowerOfTwo(uint64_t value) {
    if (value <= 1) {
        return 1;
    }
    value--;
    value = value | (value >> 1);
    value = value | (value >> Two);
    value = value | (value >> Four);
    value = value | (value >> Eight);
    value = value | (value >> SixTeen);
    value = value | (value >> ThirtyTwo);
    return value + 1;
}

uint64_t AlignDown(uint64_t value, uint64_t alignment) {
    return value & (~(alignment - 1));
}

uint64_t AlignUp(uint64_t value, uint64_t alignment) {
    return (value + (alignment - 1)) & (~(alignment - 1));
}
