#include <iostream>
#include <vector>
#define STB_IMAGE_WRITE_IMPLEMENTATION
#include <memory>

#include "stb_image_write.h"
#include "glm/glm.hpp"
#include "glm/gtc/matrix_transform.hpp"
#include "glm/gtc/constants.hpp"
#include "Camera.h"
#include "Scene.h"

#include <algorithm>
#include <chrono>


constexpr int RAYS_PER_PIXEL = 32;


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


void addTetrahedron(Scene& s, glm::vec3 p0,float l, const Material& mat, float theta = 0) {

    glm::vec3 p1 = {p0.x,p0.y+l, p0.z};
    glm::vec3 p2 = {p0.x + std::sqrt(std::pow(l,2)-std::pow(l/2,2)), p0.y+l/2, p0.z};
    glm::vec3 p3 = {p0.x + std::sqrt(std::pow(l,2)-std::pow(l/2,2))/2, p0.y+l/2, p0.z + std::sqrt(std::pow(l,2)-std::pow(l/2,2)) };


    glm::vec3 center = {p0.x + std::sqrt(std::pow(l,2)-std::pow(l/2,2))/2, p0.y+l/2, p0.z};

    const glm::mat3 R = glm::mat3(glm::rotate(glm::mat4(1.0f), theta, glm::vec3(0,0,1)));

    p0 = center + R*(p0-center);
    p1 = center + R*(p1-center);
    p2 = center + R*(p2-center);

    s.triangles.emplace_back(p0, p1, p2, mat);
    s.triangles.emplace_back(p0, p2, p3, mat);
    s.triangles.emplace_back(p3, p2, p1, mat);
    s.triangles.emplace_back(p0, p3, p1, mat);
}

int main() {
    const int W = 512, H = 512;

    Scene scene;
    Material lambertianRed = Material(glm::vec3{0.78, 0.17, 0.04}, Material::Lambertian);
    Material lambertianGreen = Material(glm::vec3{0.133, 0.545, 0.133}, Material::Lambertian);
    Material lambertianBlue = Material(glm::vec3{0.03f, 0.329f,0.467f}, Material::Lambertian);
    Material lambertianGrey = Material(glm::vec3{0.49f, 0.51f,0.5f}, Material::Lambertian);
    Material mirror = Material(glm::vec3{1.0f}, Material::Mirror);
    //Claude generated for scene geometry
    // Room: x 0..10, y -5..5, z 0..5
    float x_min = 0.0f, y_min = -5.0f, z_min = 0.0f;
    float x_max = 10.0f, y_max = 5.0f, z_max = 5.0f;

    addQuad(scene, {x_min,y_min,z_min}, {x_max,y_min,z_min}, {x_max,y_max,z_min}, {x_min,y_max,z_min}, lambertianGrey);  // floor     (+z)
    addQuad(scene, {x_min,y_min,z_max}, {x_min,y_max,z_max}, {x_max,y_max,z_max}, {x_max,y_min,z_max}, lambertianGrey);  // ceiling   (-z)
    addQuad(scene, {x_min,y_min,z_min}, {x_min,y_max,z_min}, {x_min,y_max,z_max}, {x_min,y_min,z_max}, lambertianRed);    // back wall (+x)
    addQuad(scene, {x_min,y_max,z_min}, {x_max,y_max,z_min}, {x_max,y_max,z_max}, {x_min,y_max,z_max}, lambertianRed);    // left   (-y)
    addQuad(scene, {x_min,y_min,z_min}, {x_min,y_min,z_max}, {x_max,y_min,z_max}, {x_max,y_min,z_min}, lambertianRed); // right  (+y)

    float apexX = x_max +1.75f;
    //far wall
    addQuad(scene, {x_max,y_min,z_min}, {x_max,y_min,z_max}, {apexX,0,z_max}, {apexX,0,z_min}, mirror); // right half
    addQuad(scene, {apexX,0,z_min}, {apexX,0,z_max}, {x_max,y_max,z_max}, {x_max,y_max,z_min}, lambertianGrey);   // left half
    //closing the ceiling and floor gap
    scene.triangles.emplace_back(glm::vec3{x_max,y_min,z_min}, glm::vec3{apexX,0,z_min}, glm::vec3{x_max,y_max,z_min}, lambertianGrey); // floor   (+z)
    scene.triangles.emplace_back(glm::vec3{x_max,y_min,z_max}, glm::vec3{x_max,y_max,z_max}, glm::vec3{apexX,0,z_max}, lambertianGrey); // ceiling (-z)

    //(scene, {5, -1, 1.5f}, {7, 1, 3}, lambertianGreen);
    addTetrahedron(scene,{5.5f, -1.75,1.5f}, 3.5f,lambertianBlue, glm::pi<float>());

    scene.spheres.emplace_back(glm::vec3{4.5f,0,0.8f}, 0.5f, mirror);
    scene.spheres.emplace_back(glm::vec3{5.7f,-3,1.5f}, 1.0f, lambertianGreen);

    /*scene.lights.emplace_back(
    30.0f,
    glm::vec3{4.5f, -1, 4.99f},   // v0
    glm::vec3{5.5f, -1, 4.99f},   // v1
    glm::vec3{4.5f,  1, 4.99f},   // v2
    glm::vec3{5.5f,  1, 4.99f}    // v3
);*/


    //right
    scene.lights.emplace_back(
        30.0f,
        glm::vec3{4.5f,-2.5f,z_max-0.01f},
        glm::vec3{5.5f,-2.5f,z_max-0.01f},
        glm::vec3{4.5f,-0.5f,z_max-0.01f},
        glm::vec3{5.5f,-0.5f,z_max-0.01f});

    //left
    scene.lights.emplace_back(
    20.0f,
    glm::vec3{7.0f,0.5f,z_max-0.01f},
    glm::vec3{8.5f,0.5f,z_max-0.01f},
    glm::vec3{7.0f,2.8f,z_max-0.01f},
    glm::vec3{8.5f,2.8f,z_max-0.01f});

    Camera camera{
        glm::vec3(1, 0, 2.5f),                       // eye
        glm::vec3(2, 1, 3.5f), glm::vec3(2, -1, 3.5f), // c0 top-left, c1 top-right
        glm::vec3(2, -1, 1.5f), glm::vec3(2, 1, 1.5f), // c2 bottom-right, c3 bottom-left
        W, H
    };

    std::vector<unsigned char> pixels(W * H * 3);

    auto start =
    std::chrono::high_resolution_clock::now();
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

    auto stop =
    std::chrono::high_resolution_clock::now();

    auto duration =
        duration_cast<std::chrono::microseconds>(
            stop - start);

    stbi_write_png("out.png", W, H, 3, pixels.data(), W * 3);
    std::cout << "Sparade out.png" << " Duration: "<< duration.count() << "microsec"<< std::endl;
}