#ifndef RAY_H
#define RAY_H

#include "vec3.h"

struct Ray {
    vec3 origin;
    vec3 direction; // Should be normalized

    Ray() {}
    Ray(const vec3& o, const vec3& d) : origin(o), direction(d.normalized()) {}

    vec3 at(float t) const {
        return origin + t * direction;
    }
};

#endif
