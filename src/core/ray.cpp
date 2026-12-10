#include "core/ray.h"

Point3 Ray::at(float t) const {
    return orig + t * dir;
}
