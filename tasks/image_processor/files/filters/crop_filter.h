#pragma once

#include "base_filter.h"
#include <cstddef>

class CropFilter : public BaseFilter {
public:
    CropFilter(size_t width, size_t height);

    void Apply(Image& image) const override;

private:
    size_t width_;
    size_t height_;
};