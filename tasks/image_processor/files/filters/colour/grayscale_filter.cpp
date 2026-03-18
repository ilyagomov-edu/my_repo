#include "grayscale_filter.h"

const double RED_WEIGHT = 0.299;
const double GREEN_WEIGHT = 0.587;
const double BLUE_WEIGHT = 0.114;

Pixel GrayscaleFilter::ApplyToPixel(const Pixel& pixel) const {
    double gray = RED_WEIGHT * static_cast<double>(pixel.r) + GREEN_WEIGHT * static_cast<double>(pixel.g) +
                  BLUE_WEIGHT * static_cast<double>(pixel.b);

    uint8_t value = static_cast<uint8_t>(gray);

    return Pixel{value, value, value};
}