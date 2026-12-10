#pragma once

#include <cstdlib>
#include <limits>
#include <memory>

using std::make_shared;
using std::shared_ptr;

const float infinity = std::numeric_limits<float>::infinity();
const float pi = 3.1415926535897932385f;

inline float degrees_to_radians(float degrees) {
    return degrees * pi / 180.0f;
}

// Random float [0, 1[
inline float random_float() {
    return static_cast<float>(std::rand()) / (static_cast<float>(RAND_MAX) + 1.0f);
}

// Random float [min, max[
inline float random_float(float min, float max) {
    return min + (max - min) * random_float();
}

#include "core/color.h"
#include "core/ray.h"
#include "core/vec3.h"
