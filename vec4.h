
#ifndef VEC4_H
#define VEC4_H

#include <cmath>
#include <stdexcept>

#include "vec3.h"

struct Vec4 {
    double x = 0.0;
    double y = 0.0;
    double z = 0.0;
    double w = 0.0;

    // Constructors
    constexpr Vec4() = default;

    constexpr Vec4(double x, double y, double z, double w)
        : x(x), y(y), z(z), w(w) {}

    // Construct from Vec3 with specified homogeneous coordinate
    constexpr Vec4(const Vec3& v, double w)
        : x(v.x), y(v.y), z(v.z), w(w) {}

    // Length
    double Length() const {
        return std::hypot(std::hypot(x, y), std::hypot(z, w));
    }

    double LengthSquared() const {
        return x * x + y * y + z * z + w * w;
    }

    // Distance
    static double Distance(const Vec4& a, const Vec4& b) {
        return (a - b).Length();
    }

    // Addition
    static Vec4 Add(const Vec4& a, const Vec4& b) {
        return Vec4(
            a.x + b.x,
            a.y + b.y,
            a.z + b.z,
            a.w + b.w
        );
    }

    Vec4 operator+(const Vec4& v) const {
        return Vec4(x + v.x, y + v.y, z + v.z, w + v.w);
    }

    // Subtraction
    static Vec4 Subtract(const Vec4& a, const Vec4& b) {
        return Vec4(
            a.x - b.x,
            a.y - b.y,
            a.z - b.z,
            a.w - b.w
        );
    }

    Vec4 operator-(const Vec4& v) const {
        return Vec4(x - v.x, y - v.y, z - v.z, w - v.w);
    }

    // Dot product
    static double Dot(const Vec4& a, const Vec4& b) {
        return a.x * b.x +
               a.y * b.y +
               a.z * b.z +
               a.w * b.w;
    }

    // Scalar multiplication
    Vec4 operator*(double scalar) const {
        return Vec4(
            x * scalar,
            y * scalar,
            z * scalar,
            w * scalar
        );
    }

    friend Vec4 operator*(double scalar, const Vec4& v) {
        return v * scalar;
    }

    // Component-wise multiplication
    Vec4 operator*(const Vec4& v) const {
        return Vec4(
            x * v.x,
            y * v.y,
            z * v.z,
            w * v.w
        );
    }

    // Scalar division
    Vec4 operator/(double scalar) const {
        if (scalar == 0.0) {
            throw std::domain_error("Vec4: division by zero");
        }

        return Vec4(
            x / scalar,
            y / scalar,
            z / scalar,
            w / scalar
        );
    }

    // Negation
    Vec4 operator-() const {
        return Vec4(-x, -y, -z, -w);
    }

    // Equality
    bool operator==(const Vec4& other) const {
        return x == other.x &&
               y == other.y &&
               z == other.z &&
               w == other.w;
    }

    bool operator!=(const Vec4& other) const {
        return !(*this == other);
    }

    // Approximate equality (static)
    static bool IsEqual(
        const Vec4& a,
        const Vec4& b,
        double epsilon = 0.0001
    ) {
        return std::abs(a.x - b.x) <= epsilon &&
               std::abs(a.y - b.y) <= epsilon &&
               std::abs(a.z - b.z) <= epsilon &&
               std::abs(a.w - b.w) <= epsilon;
    }

    // Approximate equality (instance)
    bool IsEqual(
        const Vec4& other,
        double epsilon = 0.0001
    ) const {
        return IsEqual(*this, other, epsilon);
    }

    // Normalization
    Vec4 Normalize() const {
        const double len = Length();

        if (len > 1e-14) {
            return *this / len;
        }

        return Vec4(0.0, 0.0, 0.0, 0.0);
    }

    bool IsNormalized() const {
        return std::abs(LengthSquared() - 1.0) <= 1e-10;
    }

    // Convert homogeneous coordinates to Vec3
    // Performs perspective division
    Vec3 ToVec3() const {
        if (std::abs(w) < 1e-14) {
            throw std::domain_error(
                "Vec4: cannot perform perspective division when w is zero"
            );
        }

        return Vec3(x / w, y / w, z / w);
    }

    // Constants
    static constexpr Vec4 Zero() {
        return {0.0, 0.0, 0.0, 0.0};
    }

    static constexpr Vec4 One() {
        return {1.0, 1.0, 1.0, 1.0};
    }

    static constexpr Vec4 UnitX() {
        return {1.0, 0.0, 0.0, 0.0};
    }

    static constexpr Vec4 UnitY() {
        return {0.0, 1.0, 0.0, 0.0};
    }

    static constexpr Vec4 UnitZ() {
        return {0.0, 0.0, 1.0, 0.0};
    }

    static constexpr Vec4 UnitW() {
        return {0.0, 0.0, 0.0, 1.0};
    }

    // Homogeneous coordinate helpers
    static constexpr Vec4 Point(const Vec3& v) {
        return {v.x, v.y, v.z, 1.0};
    }

    static constexpr Vec4 Direction(const Vec3& v) {
        return {v.x, v.y, v.z, 0.0};
    }
};

#endif // VEC4_H
