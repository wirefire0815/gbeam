#pragma once

#include "core/interval.h"
#include "core/ray.h"
#include "scene/aabb.h"
#include "scene/hit_record.h"
#include "scene/triangle.h"
#include <cstddef>
#include <cstdint>
#include <vector>

struct BVHNode {
    AABB bounds;
    uint32_t left_first = 0;
    uint32_t tri_count = 0;

    bool is_leaf() const {
        return tri_count > 0;
    }
};

static_assert(sizeof(BVHNode) == 32, "BVHNode should stay 32 bytes for cache efficiency");

class BVH {
public:
    void build(std::vector<Triangle>& triangles);
    bool hit(const Ray& r, Interval ray_t, HitRecord& rec, const std::vector<Triangle>& triangles) const;

    size_t node_count() const {
        return nodes.size();
    }

private:
    std::vector<BVHNode> nodes;

    void update_node_bounds(uint32_t node_idx, const std::vector<Triangle>& triangles);
    float find_best_split_plane(uint32_t node_idx, const std::vector<Triangle>& triangles, const std::vector<Point3>& centroids, int& best_axis, float& best_pos) const;
    void subdivide(uint32_t node_idx, std::vector<Triangle>& triangles, std::vector<Point3>& centroids);
    bool hit_node(uint32_t node_idx, const Ray& r, Interval& ray_t, HitRecord& rec, const std::vector<Triangle>& triangles) const;
};
