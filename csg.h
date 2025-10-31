#ifndef CSG_H
#define CSG_H

#include "sphere.h"
#include "ray.h"
#include <vector>
#include <algorithm>

enum class CSGOperation {
    UNION,
    INTERSECTION,
    DIFFERENCE
};

class CSGSphere {
public:
    std::vector<Sphere> spheres;
    CSGOperation operation;
    mutable Material material;

    CSGSphere() : operation(CSGOperation::UNION) {}

    bool intersect(const Ray& ray, float tMin, float tMax, HitRecord& rec) const {
        if (spheres.size() < 2) return false;

        std::vector<std::pair<float, int>> intersections;
        
        for (size_t i = 0; i < spheres.size(); i++) {
            HitRecord tempRec;
            float t = tMin;
            while (spheres[i].intersect(ray, t, tMax, tempRec)) {
                intersections.push_back({tempRec.t, static_cast<int>(i)});
                t = tempRec.t + 0.0001f;
            }
        }

        if (intersections.empty()) return false;

        std::sort(intersections.begin(), intersections.end());

        for (const auto& intersection : intersections) {
            float t = intersection.first;
            int sphereIdx = intersection.second;

            if (t < tMin || t >= tMax) continue;

            vec3 point = ray.at(t);
            bool valid = false;

            if (operation == CSGOperation::UNION) {
                valid = true;
            }
            else if (operation == CSGOperation::INTERSECTION) {
                valid = true;
                for (size_t i = 0; i < spheres.size(); i++) {
                    float dist = (point - spheres[i].center).length();
                    if (dist > spheres[i].radius + 0.001f) {
                        valid = false;
                        break;
                    }
                }
            }
            else if (operation == CSGOperation::DIFFERENCE) {
                float dist0 = (point - spheres[0].center).length();
                valid = (dist0 <= spheres[0].radius + 0.001f);
                
                if (valid) {
                    for (size_t i = 1; i < spheres.size(); i++) {
                        float dist = (point - spheres[i].center).length();
                        if (dist <= spheres[i].radius + 0.001f) {
                            valid = false;
                            break;
                        }
                    }
                }
            }

            if (valid) {
                HitRecord tempRec;
                spheres[sphereIdx].intersect(ray, tMin, tMax, tempRec);
                rec = tempRec;
                rec.material = &material;
                return true;
            }
        }

        return false;
    }
};

#endif
