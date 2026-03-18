#pragma once

#include <cstddef>
#include <cstdint>
#include <vector>

struct Pixel {
    uint8_t r;
    uint8_t g;
    uint8_t b;
};

class Image {
public:
    Image() = default;

    Image(size_t width, size_t height) {
        width_ = width;
        height_ = height;
        data_ = std::vector<std::vector<Pixel>>(height, std::vector<Pixel>(width));
    }

    size_t GetWidth() const {
        return width_;
    }

    size_t GetHeight() const {
        return height_;
    }

    Pixel& At(size_t y, size_t x) {
        return data_[y][x];
    }

    const Pixel& At(size_t y, size_t x) const {
        return data_[y][x];
    }

private:
    size_t width_ = 0;
    size_t height_ = 0;
    std::vector<std::vector<Pixel>> data_;
};