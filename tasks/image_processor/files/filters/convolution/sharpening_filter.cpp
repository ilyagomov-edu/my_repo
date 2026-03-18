#include "sharpening_filter.h"

SharpeningFilter::SharpeningFilter()
    : ConvolutionFilter({
          {0.0, -1.0, 0.0},
          {-1.0, 5.0, -1.0},
          {0.0, -1.0, 0.0},
      }) {
}
