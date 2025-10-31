#ifndef PLANE_H
#define PLANE_H

#include "vec3.h"
#include "ray.h"
#include "material.h"
#include <cmath>

struct HitRecord;

class Plane {
public:
    vec3 point;
    vec3 normal;
    Material material;

    Plane() : point(0, 0, 0), normal(0, 1, 0) {}

    Plane(const vec3& pt, const vec3& n) : point(pt), normal(n.normalized()) {}

    bool intersect(const Ray& ray, float tMin, float tMax, HitRecord& rec) const;

    vec3 getCentroid() const {
        return point;
    }

    void getBounds(vec3& minBound, vec3& maxBound) const {
        const float INF = 1e30f;
        minBound = vec3(-INF, -INF, -INF);
        maxBound = vec3(INF, INF, INF);
    }
};

bool Plane::intersect(const Ray& ray, float tMin, float tMax, HitRecord& rec) const {
    float denom = dot(normal, ray.direction);
    
    if (std::abs(denom) < 1e-6f) {
        return false;
    }
    
    float t = dot(point - ray.origin, normal) / denom;
    
    if (t < tMin || t > tMax) {
        return false;
    }
    
    rec.t = t;
    rec.point = ray.at(t);
    rec.frontFace = denom < 0;
    rec.normal = rec.frontFace ? normal : -normal;
    rec.material = const_cast<Material*>(&material);
    
    return true;
}

#endif
