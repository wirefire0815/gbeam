#pragma once

#include "core/vec3.h"
#include "scene/scene.h"
#include <cstdint>
#include <string>

bool load_obj(const std::string& path, Scene& scene, uint32_t mat_id, const Vec3& offset = Vec3(0.0f, 0.0f, 0.0f), float scale = 1.0f);
