#pragma once

#include "scene/hittable.h"
#include "core/common.h"
#include <atomic>
#include <cstdint>
#include <vector>

class Camera {
    public:
        float aspect_ratio    = 1.0f;
        int image_width       = 100;
        int image_height      = 0;
        int samples_per_pixel = 10;
        int max_depth         = 10;

        void initialize();
        void render(const Hittable& world, std::vector<uint8_t>& framebuffer, const std::atomic<bool>& cancel);

    private:
        // Color scale factor for a sum of pixel samples
        float pixel_samples_scale;
        // Camera center
        Point3 center;
        // Location of pixel 0, 0
        Point3 pixel00_loc;
        // Offset to pixel to the right
        Vec3 pixel_delta_u;
        // Offset to pixel below
        Vec3 pixel_delta_v;

        Ray get_ray(int x, int y) const;
        Color ray_color(const Ray& r, int depth, const Hittable& world) const;
        Vec3 sample_square() const;
};
