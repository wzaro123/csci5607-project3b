#ifndef BOX_H
#define BOX_H

#include "vec3.h"
#include "ray.h"
#include "material.h"
#include <algorithm>

struct HitRecord;

class Box {
public:
    vec3 minPoint;
    vec3 maxPoint;
    Material material;

    Box() : minPoint(-1, -1, -1), maxPoint(1, 1, 1) {}

    Box(const vec3& min, const vec3& max) : minPoint(min), maxPoint(max) {}

    bool intersect(const Ray& ray, float tMin, float tMax, HitRecord& rec) const;

    vec3 getCentroid() const {
        return (minPoint + maxPoint) * 0.5f;
    }

    void getBounds(vec3& minBound, vec3& maxBound) const {
        minBound = minPoint;
        maxBound = maxPoint;
    }
};

bool Box::intersect(const Ray& ray, float tMin, float tMax, HitRecord& rec) const {
    vec3 invDir(1.0f / ray.direction.x, 1.0f / ray.direction.y, 1.0f / ray.direction.z);
    
    float t1 = (minPoint.x - ray.origin.x) * invDir.x;
    float t2 = (maxPoint.x - ray.origin.x) * invDir.x;
    float t3 = (minPoint.y - ray.origin.y) * invDir.y;
    float t4 = (maxPoint.y - ray.origin.y) * invDir.y;
    float t5 = (minPoint.z - ray.origin.z) * invDir.z;
    float t6 = (maxPoint.z - ray.origin.z) * invDir.z;
    
    float tMinX = std::min(t1, t2);
    float tMaxX = std::max(t1, t2);
    float tMinY = std::min(t3, t4);
    float tMaxY = std::max(t3, t4);
    float tMinZ = std::min(t5, t6);
    float tMaxZ = std::max(t5, t6);
    
    float tNear = std::max({tMinX, tMinY, tMinZ});
    float tFar = std::min({tMaxX, tMaxY, tMaxZ});
    
    if (tNear > tFar || tFar < tMin || tNear > tMax) {
        return false;
    }
    
    float t = tNear;
    if (t < tMin) {
        t = tFar;
        if (t > tMax) {
            return false;
        }
    }
    
    rec.t = t;
    rec.point = ray.at(t);
    
    vec3 center = (minPoint + maxPoint) * 0.5f;
    vec3 p = rec.point - center;
    vec3 d = (maxPoint - minPoint) * 0.5f;
    
    const float epsilon = 0.0001f;
    vec3 normal(0, 0, 0);
    
    if (std::abs(std::abs(p.x) - d.x) < epsilon) {
        normal = vec3(p.x > 0 ? 1.0f : -1.0f, 0, 0);
    } else if (std::abs(std::abs(p.y) - d.y) < epsilon) {
        normal = vec3(0, p.y > 0 ? 1.0f : -1.0f, 0);
    } else {
        normal = vec3(0, 0, p.z > 0 ? 1.0f : -1.0f);
    }
    
    rec.frontFace = dot(ray.direction, normal) < 0;
    rec.normal = rec.frontFace ? normal : -normal;
    rec.material = const_cast<Material*>(&material);
    
    return true;
}

#endif
