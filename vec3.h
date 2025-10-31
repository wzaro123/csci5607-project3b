#ifndef VEC3_H
#define VEC3_H

#include <cmath>
#include <algorithm>

struct vec3 {
    float x, y, z;

    vec3(float x = 0, float y = 0, float z = 0) : x(x), y(y), z(z) {}

    // Vector operations
    vec3 operator+(const vec3& v) const { return vec3(x + v.x, y + v.y, z + v.z); }
    vec3 operator-(const vec3& v) const { return vec3(x - v.x, y - v.y, z - v.z); }
    vec3 operator*(float f) const { return vec3(x * f, y * f, z * f); }
    vec3 operator/(float f) const { return vec3(x / f, y / f, z / f); }
    vec3 operator*(const vec3& v) const { return vec3(x * v.x, y * v.y, z * v.z); }
    
    vec3& operator+=(const vec3& v) { x += v.x; y += v.y; z += v.z; return *this; }
    vec3& operator*=(float f) { x *= f; y *= f; z *= f; return *this; }
    
    vec3 operator-() const { return vec3(-x, -y, -z); }

    float length() const { return std::sqrt(x * x + y * y + z * z); }
    float lengthSquared() const { return x * x + y * y + z * z; }
    
    vec3 normalized() const {
        float len = length();
        if (len > 0) return (*this) / len;
        return vec3(0, 0, 0);
    }

    vec3 clamp(float min = 0.0f, float max = 1.0f) const {
        return vec3(
            std::fmin(std::fmax(x, min), max),
            std::fmin(std::fmax(y, min), max),
            std::fmin(std::fmax(z, min), max)
        );
    }
};

// Additional operators
inline vec3 operator*(float f, const vec3& v) { return v * f; }

// Dot product
inline float dot(const vec3& a, const vec3& b) {
    return a.x * b.x + a.y * b.y + a.z * b.z;
}

// Cross product
inline vec3 cross(const vec3& a, const vec3& b) {
    return vec3(
        a.y * b.z - a.z * b.y,
        a.z * b.x - a.x * b.z,
        a.x * b.y - a.y * b.x
    );
}

// Reflection: reflect incident vector off surface with normal n
inline vec3 reflect(const vec3& incident, const vec3& normal) {
    return incident - 2.0f * dot(incident, normal) * normal;
}

// Refraction using Snell's law
inline vec3 refract(const vec3& incident, const vec3& normal, float eta) {
    float cosi = -dot(incident, normal);
    float cost2 = 1.0f - eta * eta * (1.0f - cosi * cosi);
    if (cost2 < 0.0f) return vec3(0, 0, 0); // Total internal reflection
    return eta * incident + (eta * cosi - std::sqrt(cost2)) * normal;
}

#endif
