#include "scene/bvh.h"
#include <utility>

void BVH::build(std::vector<Triangle>& triangles) {
    nodes.clear();
    if (triangles.empty()) {
        return;
    }

    std::vector<Point3> centroids(triangles.size());
    for (size_t i = 0; i < triangles.size(); ++i) {
        centroids[i] = (triangles[i].v0 + triangles[i].v1 + triangles[i].v2) * (1.0f / 3.0f);
    }

    nodes.reserve(triangles.size() * 2);
    BVHNode& root = nodes.emplace_back();
    root.left_first = 0;
    root.tri_count = static_cast<uint32_t>(triangles.size());

    update_node_bounds(0, triangles);
    subdivide(0, triangles, centroids);
}

void BVH::update_node_bounds(uint32_t node_idx, const std::vector<Triangle>& triangles) {
    BVHNode& node = nodes[node_idx];
    node.bounds = AABB();

    for (uint32_t i = 0; i < node.tri_count; ++i) {
        const Triangle& tri = triangles[node.left_first + i];
        node.bounds.grow(tri.v0);
        node.bounds.grow(tri.v1);
        node.bounds.grow(tri.v2);
    }
}

void BVH::subdivide(uint32_t node_idx, std::vector<Triangle>& triangles, std::vector<Point3>& centroids) {
    const uint32_t left_first = nodes[node_idx].left_first;
    const uint32_t tri_count = nodes[node_idx].tri_count;
    if (tri_count <= 2) {
        return;
    }

    AABB centroid_bounds;
    for (uint32_t k = 0; k < tri_count; ++k) {
        centroid_bounds.grow(centroids[left_first + k]);
    }

    const Vec3 extent = centroid_bounds.bmax - centroid_bounds.bmin;
    int axis = 0;
    if (extent.y() > extent.x()) {
        axis = 1;
    }
    if (extent.z() > extent[axis]) {
        axis = 2;
    }
    if (extent[axis] <= 0.0f) {
        return;
    }

    const float split_pos = centroid_bounds.bmin[axis] + extent[axis] * 0.5f;

    int i = static_cast<int>(left_first);
    int j = i + static_cast<int>(tri_count) - 1;
    while (i <= j) {
        if (centroids[i][axis] < split_pos) {
            ++i;
        } else {
            std::swap(triangles[i], triangles[j]);
            std::swap(centroids[i], centroids[j]);
            --j;
        }
    }

    const uint32_t left_count = static_cast<uint32_t>(i) - left_first;
    if (left_count == 0 || left_count == tri_count) {
        return;
    }

    const uint32_t left_child_idx = static_cast<uint32_t>(nodes.size());
    nodes.emplace_back();
    nodes.emplace_back();

    nodes[left_child_idx].left_first = left_first;
    nodes[left_child_idx].tri_count = left_count;

    nodes[left_child_idx + 1].left_first = left_first + left_count;
    nodes[left_child_idx + 1].tri_count = tri_count - left_count;

    nodes[node_idx].left_first = left_child_idx;
    nodes[node_idx].tri_count = 0;

    update_node_bounds(left_child_idx, triangles);
    update_node_bounds(left_child_idx + 1, triangles);

    subdivide(left_child_idx, triangles, centroids);
    subdivide(left_child_idx + 1, triangles, centroids);
}

bool BVH::hit(const Ray& r, Interval ray_t, HitRecord& rec, const std::vector<Triangle>& triangles) const {
    if (nodes.empty()) {
        return false;
    }
    return hit_node(0, r, ray_t, rec, triangles);
}

bool BVH::hit_node(uint32_t node_idx, const Ray& r, Interval& ray_t, HitRecord& rec, const std::vector<Triangle>& triangles) const {
    const BVHNode& node = nodes[node_idx];
    if (!node.bounds.hit(r, ray_t)) {
        return false;
    }

    if (node.is_leaf()) {
        HitRecord temp_rec;
        bool hit_anything = false;
        for (uint32_t i = 0; i < node.tri_count; ++i) {
            if (triangles[node.left_first + i].hit(r, ray_t, temp_rec)) {
                hit_anything = true;
                ray_t.max = temp_rec.t;
                rec = temp_rec;
            }
        }
        return hit_anything;
    }

    bool hit_left = hit_node(node.left_first, r, ray_t, rec, triangles);
    bool hit_right = hit_node(node.left_first + 1, r, ray_t, rec, triangles);
    return hit_left || hit_right;
}
