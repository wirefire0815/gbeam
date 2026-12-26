#pragma once

#include "core/vec3.h"
#include "material/material.h"
#include "scene/bvh.h"
#include "scene/triangle.h"
#include <cstdint>
#include <memory>
#include <vector>

class Scene {
public:
    std::vector<Triangle> triangles;
    std::vector<std::shared_ptr<Material>> materials;
    BVH bvh;
    bool use_bvh = false;

    uint32_t add_material(std::shared_ptr<Material> mat);
    void add_triangle(const Point3& v0, const Point3& v1, const Point3& v2, uint32_t mat_id);
    void add_quad(const Point3& q, const Vec3& u, const Vec3& v, uint32_t mat_id);
    void build_bvh();
    bool hit(const Ray& r, Interval ray_t, HitRecord& rec) const;
};
