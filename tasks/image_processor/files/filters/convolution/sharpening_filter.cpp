#include "sharpening_filter.h"

const double SHARPEN_CENTER = 5.0;

SharpeningFilter::SharpeningFilter()
    : ConvolutionFilter({
          {0.0, -1.0, 0.0},
          {-1.0, SHARPEN_CENTER, -1.0},
          {0.0, -1.0, 0.0},
      }) {
}
