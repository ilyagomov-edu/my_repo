#include "parser.h"
#include "bmp.h"
#include "filter_factory.h"
#include "exceptions.h"

#include <iostream>
#include <memory>
#include <vector>

int main(int argc, char** argv) {
    try {
        Parser parser;
        ParseResult result = parser.Parse(argc, argv);

        for (const FilterDescriptor& filter : result.filters) {
            std::cout << "  -" << filter.name << '\n';
            for (const std::string& arg : filter.args) {
                std::cout << "    arg: " << arg << '\n';
            }
        }

        Image image = ReadBMP(result.input_file);

        FilterFactory factory;
        std::vector<std::unique_ptr<BaseFilter>> filters = factory.CreateFilters(result.filters);

        for (const std::unique_ptr<BaseFilter>& filter : filters) {
            filter->Apply(image);
        }

        WriteBMP(result.output_file, image);
    } catch (const AppException& e) {
        std::cout << "Error: " << e.what() << '\n';
        return 1;
    } catch (const std::exception& e) {
        std::cout << "Unexpected error: " << e.what() << '\n';
        return 1;
    }

    return 0;
}