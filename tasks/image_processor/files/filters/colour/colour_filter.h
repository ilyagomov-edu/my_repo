#pragma once

#include "../base_filter.h"

class ColourFilter : public BaseFilter {
public:
    void Apply(Image& image) const override;

protected:
    virtual Pixel ApplyToPixel(const Pixel& pixel) const = 0;
};