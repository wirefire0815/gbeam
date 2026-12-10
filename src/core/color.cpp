
#include "core/color.h"
#include "core/interval.h"

void write_color(uint8_t* dst, const Color& pixel_color) {
    auto r = linear_to_gamma(pixel_color.x());
    auto g = linear_to_gamma(pixel_color.y());
    auto b = linear_to_gamma(pixel_color.z());

    static const Interval intensity(0.000, 0.999);
    dst[0] = static_cast<uint8_t>(256 * intensity.clamp(r));
    dst[1] = static_cast<uint8_t>(256 * intensity.clamp(g));
    dst[2] = static_cast<uint8_t>(256 * intensity.clamp(b));
    dst[3] = 255;
}
