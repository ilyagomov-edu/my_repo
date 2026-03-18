#include "convolution_filter.h"

#include <algorithm>
#include <stdexcept>

namespace {
const double MIN_COLOUR = 0.0;
const double MAX_COLOUR = 255.0;
const double ROUND_SHIFT = 0.5;
}  // namespace

ConvolutionFilter::ConvolutionFilter(const std::vector<std::vector<double>>& matrix) {
    matrix_ = matrix;
}

size_t ConvolutionFilter::ClampIndex(int value, size_t border) {
    if (value < 0) {
        return 0;
    }
    if (value >= static_cast<int>(border)) {
        return border - 1;
    }
    return static_cast<size_t>(value);
}

uint8_t ConvolutionFilter::ClampColor(double value) {
    if (value < MIN_COLOUR) {
        value = MIN_COLOUR;
    }
    if (value > MAX_COLOUR) {
        value = MAX_COLOUR;
    }
    return static_cast<uint8_t>(value + ROUND_SHIFT);
}

Image ConvolutionFilter::ApplyMatrix(const Image& source, const std::vector<std::vector<double>>& matrix) {
    if (source.GetWidth() == 0 || source.GetHeight() == 0) {
        return source;
    }
    if (matrix.empty() || matrix[0].empty()) {
        throw std::invalid_argument("Convolution kernel couldn't be empty");
    }

    const size_t matrix_height = matrix.size();
    const size_t matrix_width = matrix[0].size();

    for (const std::vector<double>& row : matrix) {
        if (row.size() != matrix_width) {
            throw std::invalid_argument("Convolution kernel must be rectangular");
        }
    }

    const int center_y = static_cast<int>(matrix_height / 2);
    const int center_x = static_cast<int>(matrix_width / 2);

    Image result(source.GetWidth(), source.GetHeight());

    for (size_t y = 0; y < source.GetHeight(); ++y) {
        for (size_t x = 0; x < source.GetWidth(); ++x) {
            double red = MIN_COLOUR;
            double green = MIN_COLOUR;
            double blue = MIN_COLOUR;

            for (size_t mat_y = 0; mat_y < matrix_height; ++mat_y) {
                for (size_t mat_x = 0; mat_x < matrix_width; ++mat_x) {
                    const int source_y = static_cast<int>(y) + static_cast<int>(mat_y) - center_y;
                    const int source_x = static_cast<int>(x) + static_cast<int>(mat_x) - center_x;

                    const Pixel& pixel =
                        source.At(ClampIndex(source_y, source.GetHeight()), ClampIndex(source_x, source.GetWidth()));
                    const double coefficient = matrix[mat_y][mat_x];

                    red += coefficient * static_cast<double>(pixel.r);
                    green += coefficient * static_cast<double>(pixel.g);
                    blue += coefficient * static_cast<double>(pixel.b);
                }
            }

            result.At(y, x).r = ClampColor(red);
            result.At(y, x).g = ClampColor(green);
            result.At(y, x).b = ClampColor(blue);
        }
    }

    return result;
}

void ConvolutionFilter::Apply(Image& image) const {
    image = ApplyMatrix(image, matrix_);
}
