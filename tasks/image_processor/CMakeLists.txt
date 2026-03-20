cmake_minimum_required(VERSION 3.10)
project(image_processor)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(
    image_processor
    files/parser.cpp
    files/bmp.cpp
    files/image_processor.cpp
    files/filter_factory.cpp
    files/filters/crop_filter.cpp
    files/filters/wave_distortion_filter.cpp
    files/filters/convolution/gaussian_blur_filter.cpp
    files/filters/convolution/convolution_filter.cpp
    files/filters/convolution/edge_detection_filter.cpp
    files/filters/convolution/sharpening_filter.cpp
    files/filters/colour/colour_filter.cpp
    files/filters/colour/grayscale_filter.cpp
    files/filters/colour/negative_filter.cpp
    files/filters/convolution/boxed_blur_filter.cpp
)
