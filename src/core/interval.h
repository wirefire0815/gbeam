#pragma once

#include "core/common.h"

class Interval {
public:
    float min, max;

    Interval() : min(+infinity), max(-infinity) {}

    Interval(float min, float max) : min(min), max(max) {}

    float size() const;
    bool contains(float x) const;
    bool surrounds(float x) const;
    float clamp(float x) const;

    static const Interval empty, universe;
};
