#pragma once

#include <cstdlib>
#include <limits>
#include <memory>

using std::make_shared;
using std::shared_ptr;

const double infinity = std::numeric_limits<double>::infinity();
const double pi = 3.1415926535897932385;

inline double degrees_to_radians(double degrees) {
    return degrees * pi / 180.0;
}

// Random double [0, 1[
inline double random_double() {
    return std::rand() / (RAND_MAX + 1.0);
}

// Random double [min, max[
inline double random_double(double min, double max) {
    return min + (max - min) * random_double();
}

#include "core/color.h"
#include "core/ray.h"
#include "core/vec3.h"
