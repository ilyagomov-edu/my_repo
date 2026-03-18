#include "edge_detection_filter.h"

#include <stdexcept>

#include "../colour/grayscale_filter.h"

EdgeDetectionFilter::EdgeDetectionFilter(double threshold)
    : ConvolutionFilter({
          {0.0, -1.0, 0.0},
          {-1.0, 4.0, -1.0},
          {0.0, -1.0, 0.0},
      }),
      threshold_(threshold) {
    if (threshold_ < 0.0 || threshold_ > 1.0) {
        throw std::invalid_argument("Edge threshold must be in [0, 1]");
    }
}

void EdgeDetectionFilter::Apply(Image& image) const {
    if (image.GetWidth() == 0 || image.GetHeight() == 0) {
        return;
    }

    GrayscaleFilter grayscale;
    grayscale.Apply(image);

    Image edges = ApplyMatrix(image, matrix_);
    const double threshold_value = threshold_ * 255.0;

    for (size_t y = 0; y < image.GetHeight(); ++y) {
        for (size_t x = 0; x < image.GetWidth(); ++x) {
            uint8_t colour;

            if (edges.At(y, x).r > threshold_value) {
                colour = 255;
            } else {
                colour = 0;
            }

            Pixel& out = image.At(y, x);
            out.r = colour;
            out.g = colour;
            out.b = colour;
        }
    }
}
