#include <iostream>
#include <vector>
#define STB_IMAGE_WRITE_IMPLEMENTATION
#include <memory>

#include "stb_image_write.h"
#include "glm/glm.hpp"
#include "Camera.h"
#include "Scene.h"


constexpr int RAYS_PER_PIXEL = 128;


//Claude generated for scene geometry
void addQuad(Scene& s, glm::vec3 a, glm::vec3 b, glm::vec3 c, glm::vec3 d, const Material& mat) {
    s.triangles.emplace_back(a, b, c, mat);
    s.triangles.emplace_back(a, c, d, mat);
}
//Claude generated for scene geometry
void addBox(Scene& s, glm::vec3 lo, glm::vec3 hi, const Material& mat) {
    float x0 = lo.x, y0 = lo.y, z0 = lo.z;
    float x1 = hi.x, y1 = hi.y, z1 = hi.z;
    addQuad(s, {x0,y0,z0}, {x0,y1,z0}, {x1,y1,z0}, {x1,y0,z0}, mat); // bottom (-z)
    addQuad(s, {x0,y0,z1}, {x1,y0,z1}, {x1,y1,z1}, {x0,y1,z1}, mat); // top    (+z)
    addQuad(s, {x1,y0,z0}, {x1,y1,z0}, {x1,y1,z1}, {x1,y0,z1}, mat); // +x
    addQuad(s, {x0,y0,z0}, {x0,y0,z1}, {x0,y1,z1}, {x0,y1,z0}, mat); // -x
    addQuad(s, {x0,y1,z0}, {x0,y1,z1}, {x1,y1,z1}, {x1,y1,z0}, mat); // +y
    addQuad(s, {x0,y0,z0}, {x1,y0,z0}, {x1,y0,z1}, {x0,y0,z1}, mat); // -y
}


int main() {
    const int W = 512, H = 512;

    Scene scene;
    Material lambertianRed = Material(glm::vec3{0.86f, 0.15f,0.1f}, Material::Lambertian, 0.6);
    Material lambertianGreen = Material(glm::vec3{0.12f, 0.7f,0.15f}, Material::Lambertian, 0.78);
    Material lambertianBlue = Material(glm::vec3{0.08f, 0.1f,0.8f}, Material::Lambertian, 0.81);
    Material lambertianGrey = Material(glm::vec3{0.49f, 0.51f,0.5f}, Material::Lambertian, 0.58);
    Material mirror = Material(glm::vec3{1.0f}, Material::Mirror);
    //Claude generated for scene geometry
    // Room: x 0..10, y -3..3, z 0..5
    addQuad(scene, {0,-3,0}, {10,-3,0}, {10,3,0}, {0,3,0}, lambertianGrey);  // floor     (+z)
    addQuad(scene, {0,-3,5}, {0,3,5}, {10,3,5}, {10,-3,5}, lambertianGrey);  // ceiling   (-z)
    addQuad(scene, {10,-3,0}, {10,-3,5}, {10,3,5}, {10,3,0}, lambertianGrey); // far wall  (-x)
    addQuad(scene, {0,-3,0}, {0,3,0}, {0,3,5}, {0,-3,5}, lambertianRed);    // back wall (+x)
    addQuad(scene, {0,3,0}, {10,3,0}, {10,3,5}, {0,3,5}, mirror);    // left   (-y)
    addQuad(scene, {0,-3,0}, {0,-3,5}, {10,-3,5}, {10,-3,0}, lambertianRed); // right  (+y)

    addBox(scene, {5, -1, 1.5f}, {7, 1, 3}, lambertianGreen);

    scene.spheres.emplace_back(glm::vec3{4.5f,0,0.8f}, 0.5f, mirror);

    scene.lights.emplace_back(
    30.0f,
    glm::vec3{4.5f, -1, 4.99f},   // v0
    glm::vec3{5.5f, -1, 4.99f},   // v1
    glm::vec3{4.5f,  1, 4.99f},   // v2
    glm::vec3{5.5f,  1, 4.99f}    // v3
);

    Camera camera{
        glm::vec3(1, 0, 2.5f),                       // eye
        glm::vec3(2, 1, 3.5f), glm::vec3(2, -1, 3.5f), // c0 top-left, c1 top-right
        glm::vec3(2, -1, 1.5f), glm::vec3(2, 1, 1.5f), // c2 bottom-right, c3 bottom-left
        W, H
    };

    std::vector<unsigned char> pixels(W * H * 3);
#pragma omp parallel for schedule(dynamic)
    for (int y = 0; y < H; ++y)
        for (int x = 0; x < W; ++x) {
            std::vector<Ray> rays = camera.generateRays(x, y,RAYS_PER_PIXEL);
            glm::vec3 sum = {0,0,0};
            for (const Ray& ray : rays) {
                glm::vec3 c = scene.trace(ray, 0, true);
                sum += glm::min(c, 10.0f);

            }
            sum /= float(RAYS_PER_PIXEL);
            sum = glm::clamp(sum, 0.0f, 1.0f);
            sum=glm::pow(sum, glm::vec3{1.0f/2.2f});
            int i = (y * W + x) * 3;
            pixels[i + 0] += (unsigned char)(sum.r * 255.0f);
            pixels[i + 1] += (unsigned char)(sum.g * 255.0f);
            pixels[i + 2] += (unsigned char)(sum.b * 255.0f);
        }

    stbi_write_png("out.png", W, H, 3, pixels.data(), W * 3);
    std::cout << "Sparade out.png" << std::endl;
}