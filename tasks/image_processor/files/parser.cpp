#include "parser.h"
#include "exceptions.h"

#include <string>

ParseResult Parser::Parse(int argc, char** argv) const {
    if (argc < 3) {
        throw ParserException("Input example: ./image_processor <input.bmp> <output.bmp> [filters]");
    }

    ParseResult result;
    result.input_file = argv[1];
    result.output_file = argv[2];

    int i = 3;
    while (i < argc) {
        std::string elem = argv[i];

        if (elem.size() <= 1) {
            throw ParserException("Expected filter name starting with '-'");
        }

        FilterDescriptor filter;
        filter.name = elem.substr(1);
        ++i;

        while (i < argc) {
            std::string current = argv[i];

            if (!current.empty() && current[0] == '-') {
                break;
            }

            filter.args.push_back(current);
            ++i;
        }

        result.filters.push_back(filter);
    }

    return result;
}