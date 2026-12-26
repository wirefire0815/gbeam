#include "scene/bvh.h"
#include <utility>

namespace {

constexpr int SAH_BINS = 8;

struct Bin {
    AABB bounds;
    uint32_t tri_count = 0;
};

} // namespace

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

float BVH::find_best_split_plane(uint32_t node_idx, const std::vector<Triangle>& triangles, const std::vector<Point3>& centroids, int& best_axis, float& best_pos) const {
    const uint32_t left_first = nodes[node_idx].left_first;
    const uint32_t tri_count = nodes[node_idx].tri_count;

    AABB centroid_bounds;
    for (uint32_t i = 0; i < tri_count; ++i) {
        centroid_bounds.grow(centroids[left_first + i]);
    }

    float best_cost = infinity;
    best_axis = -1;
    best_pos = 0.0f;

    for (int axis = 0; axis < 3; ++axis) {
        const float bounds_min = centroid_bounds.bmin[axis];
        const float bounds_max = centroid_bounds.bmax[axis];
        if (bounds_max - bounds_min < 1e-6f) {
            continue;
        }

        Bin bins[SAH_BINS];
        const float scale = static_cast<float>(SAH_BINS) / (bounds_max - bounds_min);
        for (uint32_t i = 0; i < tri_count; ++i) {
            const uint32_t idx = left_first + i;
            int bin_idx = static_cast<int>((centroids[idx][axis] - bounds_min) * scale);
            if (bin_idx >= SAH_BINS) {
                bin_idx = SAH_BINS - 1;
            }
            if (bin_idx < 0) {
                bin_idx = 0;
            }
            bins[bin_idx].tri_count++;
            bins[bin_idx].bounds.grow(triangles[idx].v0);
            bins[bin_idx].bounds.grow(triangles[idx].v1);
            bins[bin_idx].bounds.grow(triangles[idx].v2);
        }

        float left_area[SAH_BINS - 1];
        float right_area[SAH_BINS - 1];
        uint32_t left_count[SAH_BINS - 1];
        uint32_t right_count[SAH_BINS - 1];

        AABB left_box;
        AABB right_box;
        uint32_t left_sum = 0;
        uint32_t right_sum = 0;

        for (int i = 0; i < SAH_BINS - 1; ++i) {
            left_sum += bins[i].tri_count;
            left_count[i] = left_sum;
            if (bins[i].tri_count > 0) {
                left_box.grow(bins[i].bounds);
            }
            left_area[i] = left_box.surface_area();

            const int r = SAH_BINS - 1 - i;
            right_sum += bins[r].tri_count;
            right_count[r - 1] = right_sum;
            if (bins[r].tri_count > 0) {
                right_box.grow(bins[r].bounds);
            }
            right_area[r - 1] = right_box.surface_area();
        }

        const float bin_width = (bounds_max - bounds_min) / static_cast<float>(SAH_BINS);
        for (int p = 0; p < SAH_BINS - 1; ++p) {
            if (left_count[p] == 0 || right_count[p] == 0) {
                continue;
            }
            const float cost = static_cast<float>(left_count[p]) * left_area[p] + static_cast<float>(right_count[p]) * right_area[p];
            if (cost < best_cost) {
                best_cost = cost;
                best_axis = axis;
                best_pos = bounds_min + static_cast<float>(p + 1) * bin_width;
            }
        }
    }

    return best_cost;
}

void BVH::subdivide(uint32_t node_idx, std::vector<Triangle>& triangles, std::vector<Point3>& centroids) {
    const uint32_t left_first = nodes[node_idx].left_first;
    const uint32_t tri_count = nodes[node_idx].tri_count;
    if (tri_count <= 2) {
        return;
    }

    int axis = -1;
    float split_pos = 0.0f;
    const float best_cost = find_best_split_plane(node_idx, triangles, centroids, axis, split_pos);
    const float parent_cost = static_cast<float>(tri_count) * nodes[node_idx].bounds.surface_area();
    if (axis == -1 || (parent_cost > 0.0f && best_cost >= parent_cost)) {
        return;
    }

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

    const Vec3 inv_dir(1.0f / r.direction().x(), 1.0f / r.direction().y(), 1.0f / r.direction().z());
    if (nodes[0].bounds.hit_dist(r, inv_dir, ray_t) == infinity) {
        return false;
    }

    struct StackEntry {
        uint32_t idx;
        float dist;
    };

    StackEntry stack[64];
    int stack_ptr = 0;
    uint32_t node_idx = 0;
    bool hit_anything = false;
    HitRecord temp_rec;

    auto pop_next = [&]() -> bool {
        while (stack_ptr > 0) {
            const StackEntry entry = stack[--stack_ptr];
            if (entry.dist <= ray_t.max) {
                node_idx = entry.idx;
                return true;
            }
        }
        return false;
    };

    while (true) {
        const BVHNode& node = nodes[node_idx];

        if (node.is_leaf()) {
            for (uint32_t i = 0; i < node.tri_count; ++i) {
                if (triangles[node.left_first + i].hit(r, ray_t, temp_rec)) {
                    hit_anything = true;
                    ray_t.max = temp_rec.t;
                    rec = temp_rec;
                }
            }
            if (!pop_next()) {
                break;
            }
            continue;
        }

        uint32_t near_idx = node.left_first;
        uint32_t far_idx = node.left_first + 1;
        float dist_near = nodes[near_idx].bounds.hit_dist(r, inv_dir, ray_t);
        float dist_far = nodes[far_idx].bounds.hit_dist(r, inv_dir, ray_t);

        if (dist_near > dist_far) {
            std::swap(dist_near, dist_far);
            std::swap(near_idx, far_idx);
        }

        if (dist_near == infinity) {
            if (!pop_next()) {
                break;
            }
        } else {
            node_idx = near_idx;
            if (dist_far < infinity && stack_ptr < 64) {
                stack[stack_ptr++] = {far_idx, dist_far};
            }
        }
    }

    return hit_anything;
}
