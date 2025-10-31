#ifndef LIGHT_H
#define LIGHT_H

#include "vec3.h"

enum class LightType {
    POINT,
    DIRECTIONAL,
    SPOT
};

struct Light {
    LightType type;
    vec3 color;
    vec3 position;
    vec3 direction;
    float angle1;
    float angle2;

    Light() : type(LightType::POINT), color(1, 1, 1), position(0, 0, 0), 
              direction(0, -1, 0), angle1(0), angle2(0) {}

    static Light createPointLight(const vec3& pos, const vec3& col) {
        Light light;
        light.type = LightType::POINT;
        light.position = pos;
        light.color = col;
        return light;
    }

    static Light createDirectionalLight(const vec3& dir, const vec3& col) {
        Light light;
        light.type = LightType::DIRECTIONAL;
        light.direction = dir.normalized();
        light.color = col;
        return light;
    }

    static Light createSpotLight(const vec3& pos, const vec3& dir, 
                                 float a1, float a2, const vec3& col) {
        Light light;
        light.type = LightType::SPOT;
        light.position = pos;
        light.direction = dir.normalized();
        light.angle1 = a1;
        light.angle2 = a2;
        light.color = col;
        return light;
    }

    vec3 getDirectionFrom(const vec3& point) const {
        if (type == LightType::DIRECTIONAL) {
            return -direction;
        } else {
            return (position - point).normalized();
        }
    }

    float getDistanceFrom(const vec3& point) const {
        if (type == LightType::DIRECTIONAL) {
            return std::numeric_limits<float>::infinity();
        }
        return (position - point).length();
    }

    float getIntensity(const vec3& point) const {
        float intensity = 1.0f;
        
        if (type == LightType::SPOT) {
            vec3 lightDir = (point - position).normalized();
            float cosAngle = dot(lightDir, direction);
            float angle = std::acos(cosAngle);

            if (angle > angle2) {
                return 0.0f;
            } else if (angle > angle1) {
                intensity *= 1.0f - (angle - angle1) / (angle2 - angle1);
            }
        }
        
        return intensity;
    }
};

#endif
