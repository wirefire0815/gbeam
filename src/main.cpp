#define STB_IMAGE_WRITE_IMPLEMENTATION

#include <SDL3/SDL_timer.h>
#include <stb_image_write.h>
#include "camera.h"
#include "gbeam.h"
#include "hittable_list.h"
#include "material.h"
#include "sphere.h"
#include <SDL3/SDL_events.h>
#include <SDL3/SDL_init.h>
#include <SDL3/SDL_pixels.h>
#include <SDL3/SDL_render.h>
#include <SDL3/SDL_video.h>
#include <atomic>
#include <cstdint>
#include <thread>
#include <vector>

int main() {

    HittableList world;

    auto material_ground = make_shared<Lambertian>(Color(0.8, 0.8, 0.0));
    auto material_center = make_shared<Lambertian>(Color(0.1, 0.2, 0.5));

    auto material_left = make_shared<Metal>(Color(0.8, 0.8, 0.8));
    auto material_right = make_shared<Metal>(Color(0.8, 0.6, 0.2));

    world.add(make_shared<Sphere>(Point3(0.0, -100.5, -1.0), 100.0, material_ground));
    world.add(make_shared<Sphere>(Point3(0.0, 0.0, -1.2), 0.5, material_center));
    world.add(make_shared<Sphere>(Point3(-1.0, 0.0, -1.0), 0.5, material_left));
    world.add(make_shared<Sphere>(Point3(1.0, 0.0, -1.0), 0.5, material_right));

    Camera cam;

    cam.aspect_ratio = 16.0 / 9.0;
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
        cam.render(world, framebuffer, cancel);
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
