#pragma once

#include <string>
#include <vector>

struct FilterDescriptor {
    std::string name;
    std::vector<std::string> args;
};

struct ParseResult {
    std::string input_file;
    std::string output_file;
    std::vector<FilterDescriptor> filters;
};

class Parser {
public:
    ParseResult Parse(int argc, char** argv) const;
};