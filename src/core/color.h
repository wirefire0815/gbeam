#pragma once

#include "core/vec3.h"
#include <cmath>
#include <cstdint>

using Color = Vec3;

inline float linear_to_gamma(float linear_component) {
    if (linear_component > 0.0f)
        return std::sqrt(linear_component);
    return 0.0f;
}

void write_color(uint8_t* dst, const Color& pixel_color);
