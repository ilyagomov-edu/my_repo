#include "bmp.h"
#include "exceptions.h"

#include <fstream>

const uint16_t BMP_SIGNATURE = 0x4D42;
const uint16_t BMP_BITS_PER_PIXEL = 24;

Image ReadBMP(const std::string& filename) {
    std::ifstream input(filename, std::ios::binary);
    if (!input) {
        throw BmpException("Cannot open input file");
    }

    BMPHeader bmp_header;
    DIBHeader dib_header;

    input.read(reinterpret_cast<char*>(&bmp_header), sizeof(bmp_header));
    input.read(reinterpret_cast<char*>(&dib_header), sizeof(dib_header));

    if (!input) {
        throw BmpException("Failed to read BMP headers");
    }

    if (bmp_header.file_type != BMP_SIGNATURE) {
        throw BmpException("File is not a BMP");
    }

    if (dib_header.bit_count != BMP_BITS_PER_PIXEL) {
        throw BmpException("Only 24-bit BMP is supported");
    }

    if (dib_header.compression != 0) {
        throw BmpException("Compressed BMP is not supported");
    }

    if (dib_header.width <= 0 || dib_header.height <= 0) {
        throw BmpException("Invalid BMP dimensions");
    }

    const size_t width = static_cast<size_t>(dib_header.width);
    const size_t height = static_cast<size_t>(dib_header.height);

    Image image(width, height);

    input.seekg(static_cast<std::streamoff>(bmp_header.offset_data), std::ios::beg);
    if (!input) {
        throw BmpException("Failed to seek to pixel data");
    }

    const size_t row_size = width * 3;
    const size_t padding = (4 - row_size % 4) % 4;

    for (size_t row = 0; row < height; ++row) {
        const size_t image_row = height - row - 1;

        for (size_t image_col = 0; image_col < width; ++image_col) {
            uint8_t b = 0;
            uint8_t g = 0;
            uint8_t r = 0;

            input.read(reinterpret_cast<char*>(&b), 1);
            input.read(reinterpret_cast<char*>(&g), 1);
            input.read(reinterpret_cast<char*>(&r), 1);

            if (!input) {
                throw BmpException("Failed to read pixel data");
            }

            image.At(image_row, image_col) = Pixel{r, g, b};
        }

        input.ignore(static_cast<std::streamsize>(padding));
    }

    return image;
}

void WriteBMP(const std::string& filename, const Image& image) {
    std::ofstream output(filename, std::ios::binary);
    if (!output) {
        throw BmpException("Cannot open output file");
    }

    const uint32_t width = static_cast<uint32_t>(image.GetWidth());
    const uint32_t height = static_cast<uint32_t>(image.GetHeight());

    const uint32_t row_size = width * 3;
    const uint32_t padding = (4 - row_size % 4) % 4;
    const uint32_t full_row_size = row_size + padding;
    const uint32_t pixel_data_size = full_row_size * height;

    BMPHeader bmp_header{};
    bmp_header.file_type = BMP_BITS_PER_PIXEL;
    bmp_header.file_size = sizeof(BMPHeader) + sizeof(DIBHeader) + pixel_data_size;
    bmp_header.offset_data = sizeof(BMPHeader) + sizeof(DIBHeader);

    DIBHeader dib_header{};
    dib_header.header_size = sizeof(DIBHeader);
    dib_header.width = static_cast<int32_t>(width);
    dib_header.height = static_cast<int32_t>(height);
    dib_header.planes = 1;
    dib_header.bit_count = BMP_BITS_PER_PIXEL;
    dib_header.compression = 0;
    dib_header.size_image = pixel_data_size;

    output.write(reinterpret_cast<const char*>(&bmp_header), sizeof(bmp_header));
    output.write(reinterpret_cast<const char*>(&dib_header), sizeof(dib_header));

    if (!output) {
        throw BmpException("Failed to write BMP headers");
    }

    for (size_t row = 0; row < height; ++row) {
        const size_t image_row = height - 1 - row;

        for (size_t col = 0; col < width; ++col) {
            const Pixel& p = image.At(image_row, col);

            output.write(reinterpret_cast<const char*>(&p.b), 1);
            output.write(reinterpret_cast<const char*>(&p.g), 1);
            output.write(reinterpret_cast<const char*>(&p.r), 1);
        }

        const uint8_t zero = 0;
        for (uint32_t i = 0; i < padding; ++i) {
            output.write(reinterpret_cast<const char*>(&zero), 1);
        }
    }

    if (!output) {
        throw BmpException("Failed to write pixel data");
    }
}