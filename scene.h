#ifndef SCENE_H
#define SCENE_H

#include "vec3.h"
#include "sphere.h"
#include "triangle.h"
#include "box.h"
#include "plane.h"
#include "light.h"
#include "camera.h"
#include "csg.h"
#include "bvh.h"
#include <vector>
#include <memory>
#include <string>
#include <fstream>
#include <sstream>
#include <iostream>
#include <cstring>

class Scene {
public:
    Camera camera;
    std::vector<Sphere> spheres;
    std::vector<Triangle> triangles;
    std::vector<Box> boxes;
    std::vector<Plane> planes;
    std::vector<CSGSphere> csgObjects;
    std::vector<Light> lights;
    std::vector<vec3> vertices;
    std::vector<vec3> normals;
    vec3 ambientLight;
    vec3 backgroundColor;
    std::string outputImageName;
    int maxDepth;
    int samplesPerPixel;
    Material currentMaterial;
    CSGSphere currentCSG;
    bool parsingCSG;
    bool useBVH;
    std::unique_ptr<BVH> bvh;

    Scene() : ambientLight(0.1f, 0.1f, 0.1f), backgroundColor(0, 0, 0), 
              outputImageName("output.png"), maxDepth(5), samplesPerPixel(1), parsingCSG(false), useBVH(true) {}

    bool loadFromFile(const std::string& filename) {
        std::ifstream file(filename);
        if (!file.is_open()) {
            std::cerr << "Error: Could not open scene file: " << filename << std::endl;
            return false;
        }

        std::string line;
        int lineNum = 0;

        while (std::getline(file, line)) {
            lineNum++;
            size_t commentPos = line.find('#');
            if (commentPos != std::string::npos) {
                line = line.substr(0, commentPos);
            }

            line.erase(0, line.find_first_not_of(" \t\r\n"));
            line.erase(line.find_last_not_of(" \t\r\n") + 1);

            if (line.empty()) continue;

            if (!parseLine(line)) {
                std::cerr << "Warning: Could not parse line " << lineNum << ": " << line << std::endl;
            }
        }

        camera.initialize();
        
        if (useBVH && !triangles.empty()) {
            std::cout << "Building BVH with " << triangles.size() << " triangles..." << std::endl;
            bvh = std::make_unique<BVH>(&triangles);
            std::cout << "BVH built with " << bvh->nodesCreated << " nodes" << std::endl;
        }
        
        return true;
    }

private:
    bool parseLine(const std::string& line) {
        std::istringstream iss(line);
        std::string command;
        iss >> command;

        if (command == "camera_pos:") {
            vec3 pos;
            iss >> pos.x >> pos.y >> pos.z;
            camera.setPosition(pos);
        }
        else if (command == "camera_fwd:") {
            vec3 fwd;
            iss >> fwd.x >> fwd.y >> fwd.z;
            camera.setForward(-fwd);
        }
        else if (command == "camera_up:") {
            vec3 up;
            iss >> up.x >> up.y >> up.z;
            camera.setUp(up);
        }
        else if (command == "camera_fov_ha:") {
            float fov;
            iss >> fov;
            camera.setFOV(fov);
        }
        else if (command == "film_resolution:") {
            int w, h;
            iss >> w >> h;
            camera.setResolution(w, h);
        }
        else if (command == "output_image:") {
            iss >> outputImageName;
        }
        else if (command == "max_depth:") {
            iss >> maxDepth;
        }
        else if (command == "samples_per_pixel:") {
            iss >> samplesPerPixel;
        }
        else if (command == "background:") {
            iss >> backgroundColor.x >> backgroundColor.y >> backgroundColor.z;
        }
        else if (command == "material:") {
            iss >> currentMaterial.ambient.x >> currentMaterial.ambient.y >> currentMaterial.ambient.z
                >> currentMaterial.diffuse.x >> currentMaterial.diffuse.y >> currentMaterial.diffuse.z
                >> currentMaterial.specular.x >> currentMaterial.specular.y >> currentMaterial.specular.z
                >> currentMaterial.shininess
                >> currentMaterial.transmissive.x >> currentMaterial.transmissive.y >> currentMaterial.transmissive.z
                >> currentMaterial.ior;
            
            currentMaterial.reflective = currentMaterial.specular;
        }
        else if (command == "sphere:") {
            vec3 center;
            float radius;
            iss >> center.x >> center.y >> center.z >> radius;
            Sphere sphere(center, radius);
            sphere.material = currentMaterial;
            
            if (parsingCSG) {
                currentCSG.spheres.push_back(sphere);
            } else {
                spheres.push_back(sphere);
            }
        }
        else if (command == "csg_union" || command == "csg_intersection" || command == "csg_difference") {
            parsingCSG = true;
            currentCSG = CSGSphere();
            currentCSG.material = currentMaterial;
            
            if (command == "csg_union") {
                currentCSG.operation = CSGOperation::UNION;
            } else if (command == "csg_intersection") {
                currentCSG.operation = CSGOperation::INTERSECTION;
            } else if (command == "csg_difference") {
                currentCSG.operation = CSGOperation::DIFFERENCE;
            }
        }
        else if (command == "csg_end") {
            if (parsingCSG) {
                csgObjects.push_back(currentCSG);
                parsingCSG = false;
                currentCSG = CSGSphere();
            }
        }
        else if (command == "point_light:") {
            vec3 color, position;
            iss >> color.x >> color.y >> color.z >> position.x >> position.y >> position.z;
            lights.push_back(Light::createPointLight(position, color));
        }
        else if (command == "directional_light:") {
            vec3 color, direction;
            iss >> color.x >> color.y >> color.z >> direction.x >> direction.y >> direction.z;
            lights.push_back(Light::createDirectionalLight(direction, color));
        }
        else if (command == "spot_light:") {
            vec3 color, position, direction;
            float angle1, angle2;
            iss >> color.x >> color.y >> color.z 
                >> position.x >> position.y >> position.z
                >> direction.x >> direction.y >> direction.z
                >> angle1 >> angle2;
            lights.push_back(Light::createSpotLight(position, direction, angle1, angle2, color));
        }
        else if (command == "ambient_light:") {
            iss >> ambientLight.x >> ambientLight.y >> ambientLight.z;
        }
        else if (command == "max_vertices:") {
            int maxVerts;
            iss >> maxVerts;
            vertices.reserve(maxVerts);
        }
        else if (command == "vertex:") {
            vec3 v;
            iss >> v.x >> v.y >> v.z;
            vertices.push_back(v);
        }
        else if (command == "max_normals:") {
            int maxNorms;
            iss >> maxNorms;
            normals.reserve(maxNorms);
        }
        else if (command == "normal:") {
            vec3 n;
            iss >> n.x >> n.y >> n.z;
            normals.push_back(n);
        }
        else if (command == "triangle:") {
            int i0, i1, i2;
            iss >> i0 >> i1 >> i2;
            if (i0 < vertices.size() && i1 < vertices.size() && i2 < vertices.size()) {
                Triangle tri(vertices[i0], vertices[i1], vertices[i2]);
                tri.material = currentMaterial;
                triangles.push_back(tri);
            }
        }
        else if (command == "normal_triangle:") {
            int i0, i1, i2, n0, n1, n2;
            iss >> i0 >> i1 >> i2 >> n0 >> n1 >> n2;
            if (i0 < vertices.size() && i1 < vertices.size() && i2 < vertices.size() &&
                n0 < normals.size() && n1 < normals.size() && n2 < normals.size()) {
                Triangle tri(vertices[i0], vertices[i1], vertices[i2],
                           normals[n0], normals[n1], normals[n2]);
                tri.material = currentMaterial;
                triangles.push_back(tri);
            }
        }
        else if (command == "box:") {
            vec3 minP, maxP;
            iss >> minP.x >> minP.y >> minP.z >> maxP.x >> maxP.y >> maxP.z;
            Box box(minP, maxP);
            box.material = currentMaterial;
            boxes.push_back(box);
        }
        else if (command == "plane:") {
            vec3 point, normal;
            iss >> point.x >> point.y >> point.z >> normal.x >> normal.y >> normal.z;
            Plane plane(point, normal);
            plane.material = currentMaterial;
            planes.push_back(plane);
        }
        else {
            return false;
        }

        return true;
    }
};

#endif
