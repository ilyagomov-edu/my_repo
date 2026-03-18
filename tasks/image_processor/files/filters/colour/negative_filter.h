#pragma once

#include "colour_filter.h"

class NegativeFilter : public ColourFilter {
protected:
    Pixel ApplyToPixel(const Pixel& pixel) const override;
};