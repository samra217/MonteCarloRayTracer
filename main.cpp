#include <iostream>
#include <vector>
#define STB_IMAGE_WRITE_IMPLEMENTATION
#include "stb_image_write.h"
#include "glm/glm.hpp"
#include "Camera.h"
#include "Scene.h"


glm::vec3 trace(const Ray& ray, const Scene& scene, int depth) {
    HitRecord hit;
    if (!scene.intersect(ray, hit))
        return glm::vec3(0.0f);                      // missed everything: black

    const Material& mat = scene.materials[hit.material_index];
    if (mat.mirror && depth < 5) {
        glm::vec3 R = glm::reflect(ray.getDirection(), hit.normal);
        Ray reflected = Ray(hit.point+1e-4f*hit.normal); //1e-4f*normal för att flytta ut från objektet
    }
    glm::vec3 color(0.0f);

    for (const PointLight& light : scene.lights) {
        glm::vec3 toLight = light.position - hit.point;
        float dist = glm::length(toLight);
        glm::vec3 L = toLight / dist;

        float cosTheta = glm::dot(hit.normal, L);
        if (cosTheta <= 0.0f) continue;             // light is behind the surface

        Ray shadowRay(hit.point + 1e-4f * hit.normal, L, RayType::SHADOW);
        HitRecord shadowHit;
        if (scene.intersect(shadowRay, shadowHit) && shadowHit.t < dist)
            continue;                                // something blocks the light


        color += mat.color * light.intensity * cosTheta;
    }
    return color;
}
//Claude generated for scene geometry
void addQuad(Scene& s, glm::vec3 a, glm::vec3 b, glm::vec3 c, glm::vec3 d, int mat) {
    s.triangles.emplace_back(a, b, c, mat);
    s.triangles.emplace_back(a, c, d, mat);
}
//Claude generated for scene geometry
void addBox(Scene& s, glm::vec3 lo, glm::vec3 hi, int mat) {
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
    const int W = 256, H = 256;

    Scene scene;
    scene.materials.push_back({glm::vec3(0.8f, 0.2f, 0.2f)});  // 0: red wall
    scene.materials.push_back({glm::vec3(0.8f)});              // 1: white
    scene.materials.push_back({glm::vec3(0.2f, 0.2f, 0.8f)});  // 2: blue
    scene.materials.push_back({glm::vec3(0.9f, 0.8f, 0.2f)});  // 3: yellow

    //Claude generated for scene geometry
    // Room: x 0..10, y -3..3, z 0..5
    addQuad(scene, {0,-3,0}, {10,-3,0}, {10,3,0}, {0,3,0}, 0);  // floor     (+z)
    addQuad(scene, {0,-3,5}, {0,3,5}, {10,3,5}, {10,-3,5}, 0);  // ceiling   (-z)
    addQuad(scene, {10,-3,0}, {10,-3,5}, {10,3,5}, {10,3,0}, 0); // far wall  (-x)
    addQuad(scene, {0,-3,0}, {0,3,0}, {0,3,5}, {0,-3,5}, 0);    // back wall (+x)
    addQuad(scene, {0,3,0}, {10,3,0}, {10,3,5}, {0,3,5}, 1);    // left, red  (-y)
    addQuad(scene, {0,-3,0}, {0,-3,5}, {10,-3,5}, {10,-3,0}, 2); // right, blue (+y)

    addBox(scene, {5, -1, 1.5f}, {7, 1, 3}, 3);

    scene.lights.push_back({glm::vec3(2, 0, 4.5f), glm::vec3(1.0f)});

    Camera camera{
        glm::vec3(1, 0, 2.5f),                       // eye
        glm::vec3(2, 1, 3.5f), glm::vec3(2, -1, 3.5f), // c0 top-left, c1 top-right
        glm::vec3(2, -1, 1.5f), glm::vec3(2, 1, 1.5f), // c2 bottom-right, c3 bottom-left
        W, H
    };

    std::vector<unsigned char> pixels(W * H * 3);
    for (int y = 0; y < H; ++y)
        for (int x = 0; x < W; ++x) {
            Ray ray = camera.generateRay(x, y);
            glm::vec3 c = trace(ray, scene, 0);
            c = glm::clamp(c, 0.0f, 1.0f);
            int i = (y * W + x) * 3;
            pixels[i + 0] = (unsigned char)(c.r * 255.0f);
            pixels[i + 1] = (unsigned char)(c.g * 255.0f);
            pixels[i + 2] = (unsigned char)(c.b * 255.0f);
        }

    stbi_write_png("out.png", W, H, 3, pixels.data(), W * 3);
    std::cout << "Sparade out.png" << std::endl;
}