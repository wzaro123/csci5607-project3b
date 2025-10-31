#ifndef RAYTRACER_H
#define RAYTRACER_H

#include "scene.h"
#include "ray.h"
#include "sphere.h"
#include "triangle.h"
#include "box.h"
#include "plane.h"
#include "csg.h"
#include <limits>
#include <algorithm>
#include <random>

class RayTracer {
public:
    Scene* scene;
    
    RayTracer(Scene* s) : scene(s) {}

    bool intersectScene(const Ray& ray, float tMin, float tMax, HitRecord& rec) {
        HitRecord tempRec;
        bool hitAnything = false;
        float closest = tMax;

        for (const auto& sphere : scene->spheres) {
            if (sphere.intersect(ray, tMin, closest, tempRec)) {
                hitAnything = true;
                closest = tempRec.t;
                rec = tempRec;
            }
        }

        for (const auto& csg : scene->csgObjects) {
            if (csg.intersect(ray, tMin, closest, tempRec)) {
                hitAnything = true;
                closest = tempRec.t;
                rec = tempRec;
            }
        }

        if (scene->bvh && scene->useBVH) {
            if (scene->bvh->intersect(ray, tMin, closest, tempRec)) {
                hitAnything = true;
                closest = tempRec.t;
                rec = tempRec;
            }
        } else {
            for (const auto& triangle : scene->triangles) {
                if (triangle.intersect(ray, tMin, closest, tempRec)) {
                    hitAnything = true;
                    closest = tempRec.t;
                    rec = tempRec;
                }
            }
        }

        for (const auto& box : scene->boxes) {
            if (box.intersect(ray, tMin, closest, tempRec)) {
                hitAnything = true;
                closest = tempRec.t;
                rec = tempRec;
            }
        }

        for (const auto& plane : scene->planes) {
            if (plane.intersect(ray, tMin, closest, tempRec)) {
                hitAnything = true;
                closest = tempRec.t;
                rec = tempRec;
            }
        }

        return hitAnything;
    }

    bool isInShadow(const vec3& point, const vec3& normal, const Light& light) {
        vec3 lightDir = light.getDirectionFrom(point);
        float lightDist = light.getDistanceFrom(point);
        
        Ray shadowRay(point + normal * 0.001f, lightDir);
        HitRecord tempRec;
        
        return intersectScene(shadowRay, 0.001f, lightDist - 0.001f, tempRec);
    }

    vec3 computeLighting(const HitRecord& rec, const Ray& ray, int depth) {
        Material* mat = rec.material;
        vec3 color(0, 0, 0);

        color += mat->ambient * scene->ambientLight;

        for (const auto& light : scene->lights) {
            if (isInShadow(rec.point, rec.normal, light)) {
                continue;
            }

            vec3 lightDir = light.getDirectionFrom(rec.point);
            float intensity = light.getIntensity(rec.point);

            float diffuseStrength = std::max(0.0f, dot(rec.normal, lightDir));
            vec3 diffuse = mat->diffuse * light.color * diffuseStrength * intensity;

            vec3 viewDir = -ray.direction;
            vec3 reflectDir = reflect(-lightDir, rec.normal);
            float specularStrength = std::pow(std::max(0.0f, dot(viewDir, reflectDir)), mat->shininess);
            vec3 specular = mat->specular * light.color * specularStrength * intensity;

            color += diffuse + specular;
        }

        if (depth < scene->maxDepth && (mat->reflective.x > 0 || mat->reflective.y > 0 || mat->reflective.z > 0)) {
            vec3 reflectDir = reflect(ray.direction, rec.normal);
            Ray reflectRay(rec.point + reflectDir * 0.001f, reflectDir);
            vec3 reflectColor = traceRay(reflectRay, depth + 1);
            color += mat->reflective * reflectColor;
        }

        if (depth < scene->maxDepth && (mat->transmissive.x > 0 || mat->transmissive.y > 0 || mat->transmissive.z > 0)) {
            float eta = rec.frontFace ? (1.0f / mat->ior) : mat->ior;
            vec3 refractDir = refract(ray.direction, rec.normal, eta);
            
            if (refractDir.lengthSquared() > 0) {
                Ray refractRay(rec.point - rec.normal * 0.001f, refractDir);
                vec3 refractColor = traceRay(refractRay, depth + 1);
                color += mat->transmissive * refractColor;
            }
        }

        return color;
    }

    vec3 traceRay(const Ray& ray, int depth = 0) {
        HitRecord rec;
        
        if (intersectScene(ray, 0.001f, std::numeric_limits<float>::infinity(), rec)) {
            return computeLighting(rec, ray, depth);
        }
        
        return scene->backgroundColor;
    }

    void render(unsigned char* pixels, int samplesPerPixel = 1) {
        int width = scene->camera.width;
        int height = scene->camera.height;
        
        #pragma omp parallel for schedule(dynamic, 1)
        for (int j = 0; j < height; j++) {
            std::random_device rd;
            std::mt19937 gen(rd());
            std::uniform_real_distribution<float> dis(0.0f, 1.0f);
            for (int i = 0; i < width; i++) {
                vec3 color(0, 0, 0);
                
                if (samplesPerPixel > 1) {
                    for (int s = 0; s < samplesPerPixel; s++) {
                        float offsetX = dis(gen);
                        float offsetY = dis(gen);
                        Ray ray = scene->camera.generateRay(i + offsetX, j + offsetY);
                        color += traceRay(ray);
                    }
                    color = color / static_cast<float>(samplesPerPixel);
                } else {
                    Ray ray = scene->camera.generateRay(i, j);
                    color = traceRay(ray);
                }
                
                color = color.clamp(0.0f, 1.0f);
                
                int index = 4 * (i + j * width);
                pixels[index + 0] = static_cast<unsigned char>(color.x * 255);
                pixels[index + 1] = static_cast<unsigned char>(color.y * 255);
                pixels[index + 2] = static_cast<unsigned char>(color.z * 255);
                pixels[index + 3] = 255;
            }
            
            if ((j + 1) % 50 == 0 || j == height - 1) {
                std::cout << "Progress: " << (j + 1) << "/" << height << " lines\r" << std::flush;
            }
        }
        std::cout << std::endl;
    }
};

#endif
