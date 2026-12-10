#include "core/vec3.h"
#include "core/common.h"
#include <cmath>

Vec3::Vec3() : e{0.0f, 0.0f, 0.0f} {}

Vec3::Vec3(float e0, float e1, float e2) : e{e0, e1, e2} {}

float Vec3::x() const {
    return e[0];
}
float Vec3::y() const {
    return e[1];
}
float Vec3::z() const {
    return e[2];
}

Vec3 Vec3::operator-() const {
    return Vec3(-e[0], -e[1], -e[2]);
}

float Vec3::operator[](int i) const {
    return e[i];
}

Vec3& Vec3::operator+=(const Vec3& v) {
    e[0] += v.e[0];
    e[1] += v.e[1];
    e[2] += v.e[2];
    return *this;
}

Vec3& Vec3::operator*=(float t) {
    e[0] *= t;
    e[1] *= t;
    e[2] *= t;
    return *this;
}

Vec3& Vec3::operator/=(float t) {
    return *this *= 1.0f / t;
}

float Vec3::length() const {
    return std::sqrt(length_squared());
}

float Vec3::length_squared() const {
    return e[0] * e[0] + e[1] * e[1] + e[2] * e[2];
}

Vec3 Vec3::random() {
    return Vec3(random_float(), random_float(), random_float());
}

Vec3 Vec3::random(float min, float max) {
    return Vec3(random_float(min, max), random_float(min, max), random_float(min, max));
}

bool Vec3::near_zero() const {
    // Return true if the vector is close to zero in all dimensions.
    auto s = 1e-6f;
    return (std::fabs(e[0]) < s) && (std::fabs(e[1]) < s) && (std::fabs(e[2]) < s);
}

Vec3 random_unit_vector() {
    while (true) {
        auto p = Vec3::random(-1.0f, 1.0f);
        auto lensq = p.length_squared();
        if (1e-30f < lensq && lensq <= 1.0f) {
            return p / std::sqrt(lensq);
        }
    }
}

Vec3 random_on_hemisphere(const Vec3& normal) {
    Vec3 on_unit_sphere = random_unit_vector();
    if (dot(on_unit_sphere, normal) > 0.0f)
        return on_unit_sphere;
    else
        return -on_unit_sphere;
}

Vec3 reflect(const Vec3& v, const Vec3& n) {
    return v - 2.0f * dot(v, n) * n;
}

std::ostream& operator<<(std::ostream& out, const Vec3& v) {
    return out << v.e[0] << ' ' << v.e[1] << ' ' << v.e[2];
}

Vec3 operator+(const Vec3& u, const Vec3& v) {
    return Vec3(u.e[0] + v.e[0], u.e[1] + v.e[1], u.e[2] + v.e[2]);
}

Vec3 operator-(const Vec3& u, const Vec3& v) {
    return Vec3(u.e[0] - v.e[0], u.e[1] - v.e[1], u.e[2] - v.e[2]);
}

Vec3 operator*(const Vec3& u, const Vec3& v) {
    return Vec3(u.e[0] * v.e[0], u.e[1] * v.e[1], u.e[2] * v.e[2]);
}

Vec3 operator*(float t, const Vec3& v) {
    return Vec3(t * v.e[0], t * v.e[1], t * v.e[2]);
}

Vec3 operator*(const Vec3& v, float t) {
    return t * v;
}

Vec3 operator/(const Vec3& v, float t) {
    return (1.0f / t) * v;
}

float dot(const Vec3& u, const Vec3& v) {
    return u.e[0] * v.e[0] + u.e[1] * v.e[1] + u.e[2] * v.e[2];
}

Vec3 cross(const Vec3& u, const Vec3& v) {
    return Vec3(
        u.e[1] * v.e[2] - u.e[2] * v.e[1],
        u.e[2] * v.e[0] - u.e[0] * v.e[2],
        u.e[0] * v.e[1] - u.e[1] * v.e[0]);
}

Vec3 unit_vector(const Vec3& v) {
    return v / v.length();
}
