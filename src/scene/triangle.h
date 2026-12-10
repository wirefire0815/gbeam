#pragma once

#include "core/interval.h"
#include "scene/hit_record.h"
#include <cstdint>

class Triangle {
public:
    Point3 v0, v1, v2;
    uint32_t mat_id;

    bool hit(const Ray&, Interval ray_t, HitRecord& rec) const;
};
