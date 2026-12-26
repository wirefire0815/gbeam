#include "scene.h"
#include "scene/triangle.h"
#include <cstdint>

uint32_t Scene::add_material(std::shared_ptr<Material> mat) {
    materials.push_back(mat);
    return static_cast<uint32_t>(materials.size() - 1);
}

void Scene::add_triangle(const Point3& v0, const Point3& v1, const Point3& v2, uint32_t mat_id) {
    triangles.push_back({v0, v1, v2, mat_id});
}

void Scene::add_quad(const Point3& q, const Vec3& u, const Vec3& v, uint32_t mat_id) {
    triangles.push_back({q, q + u, q + u + v, mat_id});
    triangles.push_back({q, q + u + v, q + v, mat_id});
}

void Scene::build_bvh() {
    bvh.build(triangles);
    use_bvh = true;
}

bool Scene::hit(const Ray& r, Interval ray_t, HitRecord& rec) const {
    if (use_bvh) {
        return bvh.hit(r, ray_t, rec, triangles);
    }

    HitRecord temp_rec;
    bool hit_anything = false;
    auto closest_so_far = ray_t.max;

    for (const auto& triangle : triangles) {
        if (triangle.hit(r, Interval(ray_t.min, closest_so_far), temp_rec)) {
            hit_anything = true;
            closest_so_far = temp_rec.t;
            rec = temp_rec;
        }
    }

    return hit_anything;
}
