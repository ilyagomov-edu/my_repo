#pragma once

#include "base_filter.h"

class WaveDistortionFilter : public BaseFilter {
public:
    WaveDistortionFilter(double amplitude_x, double amplitude_y, double frequency_x, double frequency_y);

    void Apply(Image& image) const override;

private:
    double amplitude_x_;
    double amplitude_y_;
    double frequency_x_;
    double frequency_y_;
};