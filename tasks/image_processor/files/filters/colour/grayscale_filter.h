#pragma once

#include "colour_filter.h"

class GrayscaleFilter : public ColourFilter {
protected:
    Pixel ApplyToPixel(const Pixel& pixel) const override;
};