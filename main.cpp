#ifdef _MSC_VER
#define _CRT_SECURE_NO_WARNINGS
#define _USE_MATH_DEFINES
#endif

#define STB_IMAGE_WRITE_IMPLEMENTATION
#include "stb_image_write.h"

#include "scene.h"
#include "raytracer.h"
#include <iostream>
#include <chrono>

int main(int argc, char** argv) {
    if (argc != 2) {
        std::cout << "Usage: " << argv[0] << " <scene_file>" << std::endl;
        return 1;
    }

    std::string sceneFile = argv[1];

    Scene scene;
    if (!scene.loadFromFile(sceneFile)) {
        std::cerr << "Failed to load scene file: " << sceneFile << std::endl;
        return 1;
    }

    std::cout << "Scene loaded successfully!" << std::endl;
    std::cout << "  Resolution: " << scene.camera.width << "x" << scene.camera.height << std::endl;
    std::cout << "  Samples per pixel: " << scene.samplesPerPixel << std::endl;
    std::cout << "  Spheres: " << scene.spheres.size() << std::endl;
    std::cout << "  Triangles: " << scene.triangles.size() << std::endl;
    std::cout << "  Boxes: " << scene.boxes.size() << std::endl;
    std::cout << "  Planes: " << scene.planes.size() << std::endl;
    std::cout << "  Lights: " << scene.lights.size() << std::endl;
    if (scene.lights.size() > 0) {
        std::cout << "  Light[0] color: (" << scene.lights[0].color.x << ", " 
                  << scene.lights[0].color.y << ", " << scene.lights[0].color.z << ")" << std::endl;
        std::cout << "  Light[0] pos: (" << scene.lights[0].position.x << ", " 
                  << scene.lights[0].position.y << ", " << scene.lights[0].position.z << ")" << std::endl;
    }
    std::cout << "  Ambient: (" << scene.ambientLight.x << ", " << scene.ambientLight.y << ", " << scene.ambientLight.z << ")" << std::endl;
    std::cout << "  Output: " << scene.outputImageName << std::endl;
    std::cout << std::endl;

    int width = scene.camera.width;
    int height = scene.camera.height;
    unsigned char* pixels = new unsigned char[width * height * 4];

    std::cout << "Rendering..." << std::endl;
    auto startTime = std::chrono::high_resolution_clock::now();

    RayTracer raytracer(&scene);
    raytracer.render(pixels, scene.samplesPerPixel);

    auto endTime = std::chrono::high_resolution_clock::now();
    auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(endTime - startTime);
    std::cout << "Rendering completed in " << duration.count() << " ms" << std::endl;

    std::cout << "Writing image to " << scene.outputImageName << "..." << std::endl;
    
    std::string filename = scene.outputImageName;
    int result = 0;
    
    if (filename.size() >= 4) {
        std::string ext = filename.substr(filename.size() - 4);
        if (ext == ".png" || ext == ".PNG") {
            result = stbi_write_png(filename.c_str(), width, height, 4, pixels, width * 4);
        } else if (ext == ".bmp" || ext == ".BMP") {
            result = stbi_write_bmp(filename.c_str(), width, height, 4, pixels);
        } else if (ext == ".jpg" || ext == ".JPG") {
            result = stbi_write_jpg(filename.c_str(), width, height, 4, pixels, 95);
        } else if (ext == ".tga" || ext == ".TGA") {
            result = stbi_write_tga(filename.c_str(), width, height, 4, pixels);
        } else {
            result = stbi_write_png(filename.c_str(), width, height, 4, pixels, width * 4);
        }
    } else {
        result = stbi_write_png(filename.c_str(), width, height, 4, pixels, width * 4);
    }

    if (result == 0) {
        std::cerr << "Failed to write image!" << std::endl;
        delete[] pixels;
        return 1;
    }

    std::cout << "Done!" << std::endl;

    delete[] pixels;
    return 0;
}
