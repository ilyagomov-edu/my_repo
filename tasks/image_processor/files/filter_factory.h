#pragma once

#include <functional>
#include <map>
#include <memory>
#include <string>
#include <vector>

#include "parser.h"
#include "filters/base_filter.h"

class FilterFactory {
public:
    using Creator = std::function<std::unique_ptr<BaseFilter>(const std::vector<std::string>&)>;

    FilterFactory();

    std::unique_ptr<BaseFilter> CreateFilter(const FilterDescriptor& descriptor) const;

    std::vector<std::unique_ptr<BaseFilter>> CreateFilters(const std::vector<FilterDescriptor>& descriptions) const;

private:
    std::map<std::string, Creator> filter_dict_;
};