#include "filter_factory.h"
#include "exceptions.h"

#include "filters/crop_filter.h"
#include "filters/colour/grayscale_filter.h"
#include "filters/colour/negative_filter.h"
#include "filters/convolution/gaussian_blur_filter.h"
#include "filters/convolution/edge_detection_filter.h"
#include "filters/convolution/sharpening_filter.h"
#include "filters/convolution/boxed_blur_filter.h"
#include "filters/wave_distortion_filter.h"

int ParseInt(const std::string& s) {
    size_t pos = 0;
    int value = std::stoi(s, &pos);
    if (pos != s.size()) {
        throw FilterException("Expected int number, got: " + s);
    }
    return value;
}

double ParseDouble(const std::string& s) {
    size_t pos = 0;
    double value = std::stod(s, &pos);
    if (pos != s.size()) {
        throw FilterException("Expected double number, got: " + s);
    }
    return value;
}

FilterFactory::FilterFactory() {
    filter_dict_["crop"] = [](const std::vector<std::string>& args) {
        if (args.size() != 2) {
            throw FilterException("Filter -crop requires 2 arguments: width height");
        }

        int width = ParseInt(args[0]);
        int height = ParseInt(args[1]);

        if (width <= 0 || height <= 0) {
            throw FilterException("Crop width and height must be positive");
        }

        return std::make_unique<CropFilter>(width, height);
    };

    filter_dict_["gs"] = [](const std::vector<std::string>& args) {
        if (!args.empty()) {
            throw FilterException("Filter -gs does not take arguments");
        }

        return std::make_unique<GrayscaleFilter>();
    };

    filter_dict_["sharp"] = [](const std::vector<std::string>& args) {
        if (!args.empty()) {
            throw FilterException("Filter -sharp does not take arguments");
        }

        return std::make_unique<SharpeningFilter>();
    };

    filter_dict_["boxed"] = [](const std::vector<std::string>& args) {
        if (!args.empty()) {
            throw FilterException("Filter -boxed does not take arguments");
        }

        return std::make_unique<BoxedBlurFilter>();
    };

    filter_dict_["neg"] = [](const std::vector<std::string>& args) {
        if (!args.empty()) {
            throw FilterException("Filter -neg does not take arguments");
        }

        return std::make_unique<NegativeFilter>();
    };

    filter_dict_["edge"] = [](const std::vector<std::string>& args) {
        if (args.size() != 1) {
            throw FilterException("Filter -edge requires 1 argument: threshold");
        }

        double threshold = ParseDouble(args[0]);
        if (threshold < 0.0 || threshold > 1.0) {
            throw FilterException("Edge threshold must be in range [0, 1]");
        }

        return std::make_unique<EdgeDetectionFilter>(threshold);
    };

    filter_dict_["blur"] = [](const std::vector<std::string>& args) {
        if (args.size() != 1) {
            throw FilterException("Filter -blur requires 1 argument: sigma");
        }

        double sigma = ParseDouble(args[0]);
        if (sigma <= 0.0) {
            throw FilterException("Blur sigma must be positive");
        }

        return std::make_unique<GaussianBlurFilter>(sigma);
    };

    filter_dict_["wave"] = [](const std::vector<std::string>& args) -> std::unique_ptr<BaseFilter> {
        if (args.size() != 4) {
            throw FilterException("Filter -wave requires 4 arguments: amplitude_x amplitude_y frequency_x frequency_y");
        }

        double amplitude_x = ParseDouble(args[0]);
        double amplitude_y = ParseDouble(args[1]);
        double frequency_x = ParseDouble(args[2]);
        double frequency_y = ParseDouble(args[3]);

        if (amplitude_x < 0.0 || amplitude_y < 0.0) {
            throw FilterException("Wave distortion amplitudes must be non-negative");
        }
        if (frequency_x <= 0.0 || frequency_y <= 0.0) {
            throw FilterException("Wave distortion frequencies must be positive");
        }

        return std::make_unique<WaveDistortionFilter>(amplitude_x, amplitude_y, frequency_x, frequency_y);
    };
}

std::unique_ptr<BaseFilter> FilterFactory::CreateFilter(const FilterDescriptor& descriptor) const {
    auto it = filter_dict_.find(descriptor.name);
    if (it == filter_dict_.end()) {
        throw FilterException("Unknown filter: -" + descriptor.name);
    }

    const Creator& creator = it->second;
    std::unique_ptr<BaseFilter> filter = creator(descriptor.args);
    return filter;
}

std::vector<std::unique_ptr<BaseFilter>> FilterFactory::CreateFilters(
    const std::vector<FilterDescriptor>& descriptions) const {
    std::vector<std::unique_ptr<BaseFilter>> filters;

    for (const FilterDescriptor& descriptor : descriptions) {
        filters.push_back(CreateFilter(descriptor));
    }

    return filters;
}