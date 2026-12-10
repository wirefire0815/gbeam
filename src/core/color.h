#pragma once

#include "core/vec3.h"
#include <cmath>
#include <cstdint>

using Color = Vec3;

inline double linear_to_gamma(double linear_component) {
    if (linear_component > 0)
        return std::sqrt(linear_component);
    return 0;
}

void write_color(uint8_t* dst, const Color& pixel_color);
