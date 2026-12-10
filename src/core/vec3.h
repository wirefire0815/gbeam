#pragma once

#include <ostream>

class Vec3 {
public:
    float e[3];

    Vec3();
    Vec3(float e0, float e1, float e2);

    float x() const;
    float y() const;
    float z() const;

    Vec3 operator-() const;
    float operator[](int i) const;

    Vec3& operator+=(const Vec3& v);
    Vec3& operator*=(float t);
    Vec3& operator/=(float t);

    float length() const;
    float length_squared() const;

    bool near_zero() const;

    static Vec3 random();
    static Vec3 random(float min, float max);
};

// point3 and Point3 are aliases for vec3, useful for geometric clarity in code.
using Point3 = Vec3;

std::ostream& operator<<(std::ostream& out, const Vec3& v);
Vec3 operator+(const Vec3& u, const Vec3& v);
Vec3 operator-(const Vec3& u, const Vec3& v);
Vec3 operator*(const Vec3& u, const Vec3& v);
Vec3 operator*(float t, const Vec3& v);
Vec3 operator*(const Vec3& v, float t);
Vec3 operator/(const Vec3& v, float t);

float dot(const Vec3& u, const Vec3& v);
Vec3 cross(const Vec3& u, const Vec3& v);
Vec3 unit_vector(const Vec3& v);

Vec3 random_unit_vector();
Vec3 random_on_hemisphere(const Vec3& normal);
Vec3 reflect(const Vec3& v, const Vec3& n);
