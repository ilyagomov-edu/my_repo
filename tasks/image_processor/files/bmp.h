#pragma once

#include <cstdint>
#include <string>

#include "image.h"

#pragma pack(push, 1)

struct BMPHeader {
    uint16_t file_type;
    uint32_t file_size;
    uint16_t reserved1;
    uint16_t reserved2;
    uint32_t offset_data;
};

struct DIBHeader {
    uint32_t header_size;
    uint32_t width;
    uint32_t height;
    uint16_t planes;
    uint16_t bit_count;
    uint32_t compression;
    uint32_t size_image;
    uint32_t x_pixels_per_meter;
    uint32_t y_pixels_per_meter;
    uint32_t colors_used;
    uint32_t colors_important;
};

#pragma pack(pop)

Image ReadBMP(const std::string& filename);
void WriteBMP(const std::string& filename, const Image& image);