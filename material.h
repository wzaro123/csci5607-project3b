#ifndef MATERIAL_H
#define MATERIAL_H

#include "vec3.h"

struct Material {
    vec3 diffuse;       // Diffuse color (kd)
    vec3 specular;      // Specular color (ks)
    vec3 ambient;       // Ambient color (ka)
    float shininess;    // Phong exponent
    vec3 reflective;    // Reflective color (kr)
    vec3 transmissive;  // Transmissive color (kt)
    float ior;          // Index of refraction

    Material() 
        : ambient(0, 0, 0), diffuse(1, 1, 1), specular(0, 0, 0),
          shininess(5), reflective(0, 0, 0), transmissive(0, 0, 0), ior(1.0f) {}
};

#endif
