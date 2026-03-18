#include "grayscale_filter.h"

Pixel GrayscaleFilter::ApplyToPixel(const Pixel& pixel) const {
    double gray = 0.299 * static_cast<double>(pixel.r) + 0.587 * static_cast<double>(pixel.g) +
                  0.114 * static_cast<double>(pixel.b);

    uint8_t value = static_cast<uint8_t>(gray);

    return Pixel{value, value, value};
}