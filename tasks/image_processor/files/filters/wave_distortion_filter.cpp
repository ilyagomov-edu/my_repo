#include "wave_distortion_filter.h"

#include <cmath>
#include <stdexcept>

int ClampInt(int value, int min_value, int max_value) {
    if (value <= min_value) {
        return min_value;
    }
    return max_value;
}

WaveDistortionFilter::WaveDistortionFilter(double amplitude_x, double amplitude_y, double frequency_x,
                                           double frequency_y) {
    if (amplitude_x < 0.0 || amplitude_y < 0.0) {
        throw std::invalid_argument("Wave distortion amplitudes must be non-negative");
    }

    if (frequency_x <= 0.0 || frequency_y <= 0.0) {
        throw std::invalid_argument("Wave distortion frequencies must be positive");
    }

    amplitude_x_ = amplitude_x;
    amplitude_y_ = amplitude_y;
    frequency_x_ = frequency_x;
    frequency_y_ = frequency_y;
}

void WaveDistortionFilter::Apply(Image& image) const {
    if (image.GetWidth() == 0 || image.GetHeight() == 0) {
        return;
    }

    Image source = image;

    const int width = static_cast<int>(image.GetWidth());
    const int height = static_cast<int>(image.GetHeight());

    for (int y = 0; y < height; ++y) {
        for (int x = 0; x < width; ++x) {
            const double offset_x = amplitude_x_ * std::sin(static_cast<double>(y) / frequency_x_);
            const double offset_y = amplitude_y_ * std::sin(static_cast<double>(x) / frequency_y_);

            const int new_x = ClampInt(static_cast<int>(std::lround(static_cast<double>(x) + offset_x)), 0, width - 1);
            const int new_y = ClampInt(static_cast<int>(std::lround(static_cast<double>(y) + offset_y)), 0, height - 1);

            image.At(y, x) = source.At(new_y, new_x);
        }
    }
}