#ifndef CAMERA_H
#define CAMERA_H

#include "vec3.h"
#include "ray.h"
#include <cmath>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

class Camera {
public:
    vec3 position;
    vec3 forward;
    vec3 up;
    vec3 right;
    float fovHalfAngle; // Half angle in degrees
    int width, height;
    
    float viewportDistance;
    float viewportHalfWidth;
    float viewportHalfHeight;

    Camera() : position(0, 0, 0), forward(0, 0, -1), up(0, 1, 0), 
               fovHalfAngle(45), width(640), height(480) {
        initialize();
    }

    void setPosition(const vec3& pos) { position = pos; }
    void setForward(const vec3& fwd) { forward = fwd.normalized(); }
    void setUp(const vec3& u) { up = u.normalized(); }
    void setFOV(float halfAngle) { fovHalfAngle = halfAngle; }
    void setResolution(int w, int h) { width = w; height = h; }

    void initialize() {
        forward = forward.normalized();
        right = cross(forward, up).normalized();
        up = cross(right, forward).normalized();
        
        float aspectRatio = float(width) / float(height);
        viewportHalfHeight = std::tan(fovHalfAngle * M_PI / 180.0f);
        viewportHalfWidth = aspectRatio * viewportHalfHeight;
        viewportDistance = 1.0f;
    }

    Ray generateRay(float u, float v) const {
        // u, v in [0, 1]
        float x = (u - 0.5f) * 2.0f * viewportHalfWidth;
        float y = (0.5f - v) * 2.0f * viewportHalfHeight;
        
        vec3 target = position + viewportDistance * forward + x * right + y * up;
        vec3 direction = (target - position).normalized();
        
        return Ray(position, direction);
    }

    Ray generateRay(int pixelX, int pixelY) const {
        float u = (pixelX + 0.5f) / width;
        float v = (pixelY + 0.5f) / height;
        return generateRay(u, v);
    }
};

#endif
