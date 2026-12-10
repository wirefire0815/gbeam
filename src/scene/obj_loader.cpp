#include "scene/obj_loader.h"
#include <tiny_obj_loader.h>
#include <iostream>

bool load_obj(const std::string& path, Scene& scene, uint32_t mat_id, const Vec3& offset, float scale) {
    tinyobj::ObjReaderConfig config;
    config.triangulate = true;

    tinyobj::ObjReader reader;
    if (!reader.ParseFromFile(path, config)) {
        if (!reader.Error().empty()) {
            std::cerr << "TinyObjReader error: " << reader.Error() << '\n';
        }
        return false;
    }

    if (!reader.Warning().empty()) {
        std::clog << "TinyObjReader warning: " << reader.Warning() << '\n';
    }

    const auto& attrib = reader.GetAttrib();
    const auto& shapes = reader.GetShapes();

    auto get_vertex = [&](const tinyobj::index_t& idx) -> Point3 {
        size_t base = static_cast<size_t>(idx.vertex_index) * 3;
        return Point3(attrib.vertices[base + 0], attrib.vertices[base + 1], attrib.vertices[base + 2]) * scale + offset;
    };

    for (const auto& shape : shapes) {
        size_t index_offset = 0;
        for (size_t f = 0; f < shape.mesh.num_face_vertices.size(); ++f) {
            size_t fv = static_cast<size_t>(shape.mesh.num_face_vertices[f]);
            if (fv == 3) {
                Point3 v0 = get_vertex(shape.mesh.indices[index_offset + 0]);
                Point3 v1 = get_vertex(shape.mesh.indices[index_offset + 1]);
                Point3 v2 = get_vertex(shape.mesh.indices[index_offset + 2]);
                scene.add_triangle(v0, v1, v2, mat_id);
            }
            index_offset += fv;
        }
    }

    return true;
}
