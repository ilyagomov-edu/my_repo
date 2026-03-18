#include "negative_filter.h"

const uint8_t MAX_COLOUR = 255;

Pixel NegativeFilter::ApplyToPixel(const Pixel& pixel) const {
    return Pixel{static_cast<uint8_t>(MAX_COLOUR - pixel.r), static_cast<uint8_t>(MAX_COLOUR - pixel.g),
                 static_cast<uint8_t>(MAX_COLOUR - pixel.b)};
}