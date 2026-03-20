#include "boxed_blur_filter.h"

BoxedBlurFilter::BoxedBlurFilter()
    : ConvolutionFilter({
          {1.0, 1.0, 1.0},
          {1.0, 1.0, 1.0},
          {1.0, 1.0, 1.0},
      }) {
}
