#include "gaussian_blur_filter.h"

#include <algorithm>
#include <cmath>
#include <stdexcept>
#include <vector>

double CheckSigma(double sigma) {
    if (sigma <= 0.0) {
        throw std::invalid_argument("Blur sigma must be positive");
    }
    return sigma;
}

std::vector<double> BuildMatrix1D(double sigma) {
    const int radius = std::max(1, static_cast<int>(std::ceil(3.0 * sigma)));
    std::vector<double> matrix(2 * radius + 1);

    const double sigma_sq = sigma * sigma;
    double sum = 0.0;

    for (int i = -radius; i <= radius; ++i) {
        const double exponent = -(static_cast<double>(i * i)) / (2.0 * sigma_sq);
        const double value = std::exp(exponent);

        matrix[static_cast<size_t>(i + radius)] = value;
        sum += value;
    }

    for (double& value : matrix) {
        value /= sum;
    }

    return matrix;
}

std::vector<std::vector<double>> BuildHorizontalMatrix(double sigma) {
    return {BuildMatrix1D(sigma)};
}

std::vector<std::vector<double>> BuildVerticalMatrix(const std::vector<double>& matrix_1d) {
    std::vector<std::vector<double>> matrix(matrix_1d.size(), std::vector<double>(1));

    for (size_t i = 0; i < matrix_1d.size(); ++i) {
        matrix[i][0] = matrix_1d[i];
    }

    return matrix;
}

GaussianBlurFilter::GaussianBlurFilter(double sigma) : ConvolutionFilter(BuildHorizontalMatrix(CheckSigma(sigma))) {
}

void GaussianBlurFilter::Apply(Image& image) const {
    if (image.GetWidth() == 0 || image.GetHeight() == 0) {
        return;
    }

    const std::vector<double>& horizontal_matrix_1d = matrix_[0];
    const std::vector<std::vector<double>> vertical_matrix = BuildVerticalMatrix(horizontal_matrix_1d);

    Image horizontal = ApplyMatrix(image, matrix_);
    image = ApplyMatrix(horizontal, vertical_matrix);
}