#pragma once

#include "convolution_filter.h"

class GaussianBlurFilter : public ConvolutionFilter {
public:
    explicit GaussianBlurFilter(double sigma);

    void Apply(Image& image) const override;
};