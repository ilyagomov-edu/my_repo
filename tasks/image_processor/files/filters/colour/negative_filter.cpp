#include "negative_filter.h"

Pixel NegativeFilter::ApplyToPixel(const Pixel& pixel) const {
    return Pixel{static_cast<uint8_t>(255 - pixel.r), static_cast<uint8_t>(255 - pixel.g),
                 static_cast<uint8_t>(255 - pixel.b)};
}