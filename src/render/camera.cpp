#include "render/camera.h"
#include "core/color.h"
#include "core/common.h"
#include "material/material.h"
#include "core/vec3.h"
#include "scene/scene.h"
#include <cassert>
#include <iostream>

void Camera::render(const Scene& scene, std::vector<uint8_t>& framebuffer, const std::atomic<bool>& cancel) {
    assert(framebuffer.size() == static_cast<size_t>(image_width) * image_height * 4);

    for (int y = 0; y < image_height; ++y) {
        if (cancel.load(std::memory_order_relaxed)) {
            std::clog << "\rCancelled.              \n";
            return;
        }
        std::clog << "\rScanlines remaining : " << (image_height - y) << ' ' << std::flush;
        for (int x = 0; x < image_width; ++x) {
            Color pixel_color(0, 0, 0);
            for (int sample = 0; sample < samples_per_pixel; ++sample) {
                Ray r = get_ray(x, y);
                pixel_color += ray_color(r, max_depth, scene);
            }
            size_t idx = (static_cast<size_t>(y) * image_width + x) * 4;
            write_color(&framebuffer[idx], pixel_samples_scale * pixel_color);
        }
    }
    std::clog << "\rDone.                   \n";
}

void Camera::initialize() {
    image_height = int(image_width / aspect_ratio);
    image_height = (image_height < 1) ? 1 : image_height;

    pixel_samples_scale = 1.0f / samples_per_pixel;

    center = Point3(0.0f, 0.0f, 1.0f);

    // distance from viewport to camera center point
    auto focal_length = 2.0f;
    auto viewport_height = 2.0f;
    auto viewport_width = viewport_height * (float(image_width) / image_height);

    auto viewport_u = Vec3(viewport_width, 0.0f, 0.0f);
    auto viewport_v = Vec3(0.0f, -viewport_height, 0.0f);

    pixel_delta_u = viewport_u / float(image_width);
    pixel_delta_v = viewport_v / float(image_height);

    auto viewport_upper_left = center - Vec3(0.0f, 0.0f, focal_length) - viewport_u / 2.0f - viewport_v / 2.0f;
    pixel00_loc = viewport_upper_left + 0.5f * (pixel_delta_u + pixel_delta_v);
}
Color Camera::ray_color(const Ray& r, int depth, const Scene& scene) const {
    if (depth <= 0)
        return Color(0.0f, 0.0f, 0.0f);

    HitRecord rec;
    if (scene.hit(r, Interval(0.001f, infinity), rec)) {
        Ray scattered;
        Color attenuation;
        if (scene.materials[rec.mat_id]->scatter(r, rec, attenuation, scattered))
            return attenuation * ray_color(scattered, depth - 1, scene);
        return Color(0.0f, 0.0f, 0.0f);
    }

    Vec3 unit_direction = unit_vector(r.direction());
    auto a = 0.5f * (unit_direction.y() + 1.0f);
    return (1.0f - a) * Color(1.0f, 1.0f, 1.0f) + a * Color(0.5f, 0.7f, 1.0f);
}

Ray Camera::get_ray(int x, int y) const {
    auto offset = sample_square();
    auto pixel_sample = pixel00_loc + ((x + offset.x()) * pixel_delta_u) + ((y + offset.y()) * pixel_delta_v);

    auto ray_origin = center;
    auto ray_direction = pixel_sample - ray_origin;

    return Ray(ray_origin, ray_direction);
}

// Returns the vector to a random point in the [-.5, -.5] - [+.5, +.5] unit square
Vec3 Camera::sample_square() const {
    return Vec3(random_float() - 0.5f, random_float() - 0.5f, 0.0f);
}
