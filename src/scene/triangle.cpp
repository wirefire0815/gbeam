#include "scene/triangle.h"
#include "core/interval.h"
#include "core/ray.h"
#include "core/vec3.h"
#include "scene/hit_record.h"
#include <cmath>

constexpr float epsilon = 1e-6f;

bool Triangle::hit(const Ray& r, Interval ray_t, HitRecord& rec) const {

    Vec3 edge1 = v1 - v0;
    Vec3 edge2 = v2 - v0;

    Vec3 pvec = cross(r.direction(), edge2);

    float det = dot(edge1, pvec);

    if (std::fabs(det) < epsilon)
        return false;

    float inv_det = 1.0f / det;

    Vec3 tvec = r.origin() - v0;
    float u = dot(tvec, pvec) * inv_det;
    if (u < 0.0f || u > 1.0f)
        return false;

    Vec3 qvec = cross(tvec, edge1);
    float v = dot(r.direction(), qvec) * inv_det;
    if (v < 0.0f || u + v > 1.0f)
        return false;

    float t = dot(edge2, qvec) * inv_det;
    if (!ray_t.surrounds(t))
        return false;

    rec.t = t;
    rec.p = r.at(t);
    Vec3 outward_normal = unit_vector(cross(edge1, edge2));
    rec.set_face_normal(r, outward_normal);
    rec.mat_id = mat_id;

    return true;
}
