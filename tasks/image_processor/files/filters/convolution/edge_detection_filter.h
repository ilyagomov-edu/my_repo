#pragma once

#include "convolution_filter.h"

class EdgeDetectionFilter : public ConvolutionFilter {
public:
    explicit EdgeDetectionFilter(double threshold);

    void Apply(Image& image) const override;

private:
    double threshold_;
};
