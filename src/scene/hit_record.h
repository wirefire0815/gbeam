#pragma once

#include "core/interval.h"
#include "core/ray.h"
#include "core/vec3.h"
#include <cstdint>

class HitRecord {
public:
    Point3 p;
    Vec3 normal;
    float t;
    bool front_face;
    uint32_t mat_id;

    void set_face_normal(const Ray& r, const Vec3& outward_normal);
};
