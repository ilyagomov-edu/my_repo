#pragma once

#include "../base_filter.h"

#include <vector>

class ConvolutionFilter : public BaseFilter {
public:
    explicit ConvolutionFilter(const std::vector<std::vector<double>>& matrix);

    void Apply(Image& image) const override;

protected:
    static size_t ClampIndex(int value, size_t limit);
    static uint8_t ClampColor(double value);
    static Image ApplyMatrix(const Image& source, const std::vector<std::vector<double>>& matrix);

    std::vector<std::vector<double>> matrix_;
};
