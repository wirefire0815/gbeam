#pragma once

#include "core/common.h"
#include "core/interval.h"
#include "core/ray.h"
#include "core/vec3.h"

struct AABB {
    Point3 bmin = Point3(infinity, infinity, infinity);
    Point3 bmax = Point3(-infinity, -infinity, -infinity);

    void grow(const Point3& p);
    void grow(const AABB& other);
    float surface_area() const;
    bool hit(const Ray& r, Interval ray_t) const;
};
