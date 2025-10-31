#ifndef TRIANGLE_H
#define TRIANGLE_H

#include "vec3.h"
#include "ray.h"
#include "material.h"
#include <algorithm>

struct HitRecord;

class Triangle {
public:
    vec3 v0, v1, v2;
    vec3 n0, n1, n2;
    bool hasVertexNormals;
    Material material;

    Triangle() : v0(0, 0, 0), v1(0, 0, 0), v2(0, 0, 0), 
                 n0(0, 1, 0), n1(0, 1, 0), n2(0, 1, 0), 
                 hasVertexNormals(false) {}

    Triangle(const vec3& vertex0, const vec3& vertex1, const vec3& vertex2) 
        : v0(vertex0), v1(vertex1), v2(vertex2), hasVertexNormals(false) {
        vec3 faceNormal = cross(v1 - v0, v2 - v0).normalized();
        n0 = n1 = n2 = faceNormal;
    }

    Triangle(const vec3& vertex0, const vec3& vertex1, const vec3& vertex2,
             const vec3& normal0, const vec3& normal1, const vec3& normal2)
        : v0(vertex0), v1(vertex1), v2(vertex2), 
          n0(normal0.normalized()), n1(normal1.normalized()), n2(normal2.normalized()), 
          hasVertexNormals(true) {}

    bool intersect(const Ray& ray, float tMin, float tMax, HitRecord& rec) const;

    vec3 getCentroid() const {
        return (v0 + v1 + v2) / 3.0f;
    }

    void getBounds(vec3& minBound, vec3& maxBound) const {
        minBound = vec3(
            std::min({v0.x, v1.x, v2.x}),
            std::min({v0.y, v1.y, v2.y}),
            std::min({v0.z, v1.z, v2.z})
        );
        maxBound = vec3(
            std::max({v0.x, v1.x, v2.x}),
            std::max({v0.y, v1.y, v2.y}),
            std::max({v0.z, v1.z, v2.z})
        );
    }
};

bool Triangle::intersect(const Ray& ray, float tMin, float tMax, HitRecord& rec) const {
    const float EPSILON = 0.0000001f;
    
    vec3 edge1 = v1 - v0;
    vec3 edge2 = v2 - v0;
    vec3 h = cross(ray.direction, edge2);
    float a = dot(edge1, h);
    
    if (a > -EPSILON && a < EPSILON) {
        return false;
    }
    
    float f = 1.0f / a;
    vec3 s = ray.origin - v0;
    float u = f * dot(s, h);
    
    if (u < 0.0f || u > 1.0f) {
        return false;
    }
    
    vec3 q = cross(s, edge1);
    float v = f * dot(ray.direction, q);
    
    if (v < 0.0f || u + v > 1.0f) {
        return false;
    }
    
    float t = f * dot(edge2, q);
    
    if (t < tMin || t > tMax) {
        return false;
    }
    
    rec.t = t;
    rec.point = ray.at(t);
    
    if (hasVertexNormals) {
        float w = 1.0f - u - v;
        rec.normal = (n0 * w + n1 * u + n2 * v).normalized();
    } else {
        rec.normal = cross(edge1, edge2).normalized();
    }
    
    rec.frontFace = dot(ray.direction, rec.normal) < 0;
    if (!rec.frontFace) {
        rec.normal = -rec.normal;
    }
    
    rec.material = const_cast<Material*>(&material);
    
    return true;
}

#endif
