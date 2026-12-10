#include <SDL3/SDL_timer.h>
#include <stb_image_write.h>
#include "render/camera.h"
#include "core/common.h"
#include "material/material.h"
#include "scene/scene.h"
#include <SDL3/SDL_events.h>
#include <SDL3/SDL_init.h>
#include <SDL3/SDL_pixels.h>
#include <SDL3/SDL_render.h>
#include <SDL3/SDL_video.h>
#include <atomic>
#include <chrono>
#include <cstdint>
#include <iostream>
#include <thread>
#include <vector>

int main() {

    Scene scene;

    uint32_t material_ground = scene.add_material(make_shared<Lambertian>(Color(0.8f, 0.8f, 0.0f)));
    uint32_t material_center = scene.add_material(make_shared<Lambertian>(Color(0.1f, 0.2f, 0.5f)));
    uint32_t material_right = scene.add_material(make_shared<Metal>(Color(0.8f, 0.8f, 0.8f)));

    scene.add_quad(Point3(-5.0f, -0.5f, -6.0f), Vec3(10.0f, 0.0f, 0.0f), Vec3(0.0f, 0.0f, 10.0f), material_ground);
    scene.add_triangle(Point3(-0.6f, -0.5f, -1.2f), Point3(0.6f, -0.5f, -1.2f), Point3(0.0f, 0.6f, -1.2f), material_center);
    scene.add_triangle(Point3(0.7f, -0.5f, -1.0f), Point3(1.5f, -0.5f, -1.6f), Point3(1.0f, 0.5f, -1.3f), material_right);

    Camera cam;

    cam.aspect_ratio = 16.0f / 9.0f;
    cam.image_width = 960;
    cam.samples_per_pixel = 100;
    cam.max_depth = 16;
    cam.initialize();

    SDL_Window* window;
    SDL_Renderer* renderer;
    bool done = false;

    SDL_Init(SDL_INIT_VIDEO);

    SDL_CreateWindowAndRenderer("gbeam", cam.image_width, cam.image_height, 0, &window, &renderer);

    SDL_Texture* texture = SDL_CreateTexture(renderer, SDL_PIXELFORMAT_RGBA32, SDL_TEXTUREACCESS_STREAMING, cam.image_width, cam.image_height);

    std::vector<uint8_t> framebuffer(static_cast<size_t>(cam.image_width) * cam.image_height * 4, 0);
    std::atomic<bool> cancel{false};
    std::atomic<bool> render_done{false};
    bool final_upload_done = false;

    std::thread render_thread([&]() {
        auto start = std::chrono::steady_clock::now();
        cam.render(scene, framebuffer, cancel);
        auto end = std::chrono::steady_clock::now();
        auto ms = std::chrono::duration_cast<std::chrono::milliseconds>(end - start).count();
        std::clog << "Render time: " << ms << " ms (" << scene.triangles.size() << " triangles)\n";

        if (!cancel.load(std::memory_order_relaxed)) {
            stbi_write_png("output.png", cam.image_width, cam.image_height, 4, framebuffer.data(), cam.image_width * 4);
        }
        render_done.store(true, std::memory_order_release);
    });

    while (!done) {
        SDL_Event event;

        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_EVENT_QUIT) {
                done = true;
                cancel.store(true, std::memory_order_relaxed);
            }
        }

        if (!final_upload_done) {
            bool finished = render_done.load(std::memory_order_acquire);
            SDL_UpdateTexture(texture, nullptr, framebuffer.data(), cam.image_width * 4);
            if (finished) {
                final_upload_done = true;
            }
        }

        SDL_RenderClear(renderer);
        SDL_RenderTexture(renderer, texture, nullptr, nullptr);
        SDL_RenderPresent(renderer);
        SDL_Delay(16);
    }

    cancel.store(true, std::memory_order_relaxed);
    render_thread.join();

    SDL_DestroyTexture(texture);
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
    return 0;
}
