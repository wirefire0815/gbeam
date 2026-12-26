#include "scene/aabb.h"
#include <cmath>
#include <utility>

void AABB::grow(const Point3& p) {
    for (int i = 0; i < 3; ++i) {
        bmin.e[i] = std::fmin(bmin.e[i], p[i]);
        bmax.e[i] = std::fmax(bmax.e[i], p[i]);
    }
}

void AABB::grow(const AABB& other) {
    grow(other.bmin);
    grow(other.bmax);
}

float AABB::surface_area() const {
    Vec3 e = bmax - bmin;
    if (e.x() < 0.0f || e.y() < 0.0f || e.z() < 0.0f) {
        return 0.0f;
    }
    return 2.0f * (e.x() * e.y() + e.y() * e.z() + e.z() * e.x());
}

bool AABB::hit(const Ray& r, Interval ray_t) const {
    const Vec3 inv_dir(1.0f / r.direction().x(), 1.0f / r.direction().y(), 1.0f / r.direction().z());
    return hit_dist(r, inv_dir, ray_t) < infinity;
}

float AABB::hit_dist(const Ray& r, const Vec3& inv_dir, Interval ray_t) const {
    for (int a = 0; a < 3; ++a) {
        float t0 = (bmin[a] - r.origin()[a]) * inv_dir[a];
        float t1 = (bmax[a] - r.origin()[a]) * inv_dir[a];

        if (inv_dir[a] < 0.0f) {
            std::swap(t0, t1);
        }

        ray_t.min = t0 > ray_t.min ? t0 : ray_t.min;
        ray_t.max = t1 < ray_t.max ? t1 : ray_t.max;

        if (ray_t.max < ray_t.min) {
            return infinity;
        }
    }

    return ray_t.min;
}
