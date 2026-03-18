#pragma once

#include "../image.h"

class BaseFilter {
public:
    virtual ~BaseFilter() = default;
    virtual void Apply(Image& image) const = 0;
};