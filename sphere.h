#ifndef SPHERE_H
#define SPHERE_H

#include "vec3.h"
#include "ray.h"
#include "material.h"
#include <cmath>
#include <limits>

struct HitRecord {
    float t;           // Parameter along ray
    vec3 point;        // Hit point
    vec3 normal;       // Surface normal at hit point
    Material* material; // Material at hit point
    bool frontFace;    // Did ray hit from outside?

    void setFaceNormal(const Ray& ray, const vec3& outwardNormal) {
        frontFace = dot(ray.direction, outwardNormal) < 0;
        normal = frontFace ? outwardNormal : -outwardNormal;
    }
};

class Sphere {
public:
    vec3 center;
    float radius;
    Material material;

    Sphere() : center(0, 0, 0), radius(1.0f) {}
    Sphere(const vec3& c, float r) : center(c), radius(r) {}

    bool intersect(const Ray& ray, float tMin, float tMax, HitRecord& rec) const {
        vec3 oc = ray.origin - center;
        float a = ray.direction.lengthSquared();
        float halfB = dot(oc, ray.direction);
        float c = oc.lengthSquared() - radius * radius;
        float discriminant = halfB * halfB - a * c;

        if (discriminant < 0) return false;

        float sqrtd = std::sqrt(discriminant);
        float root = (-halfB - sqrtd) / a;

        // Check if root is in acceptable range
        if (root < tMin || root > tMax) {
            root = (-halfB + sqrtd) / a;
            if (root < tMin || root > tMax) {
                return false;
            }
        }

        rec.t = root;
        rec.point = ray.at(root);
        vec3 outwardNormal = (rec.point - center) / radius;
        rec.setFaceNormal(ray, outwardNormal);
        rec.material = const_cast<Material*>(&material);

        return true;
    }
};

#endif
