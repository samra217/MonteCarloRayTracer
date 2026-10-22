//
// Created by Samuel Swahn Rasch on 2026-10-08.
//

#ifndef CAMERA_H
#define CAMERA_H
#include <glm/glm.hpp>
#include <ctime>
#include "Ray.h"
#include <random>

class Camera {
public:
    glm::vec3 eye;
    glm::vec3 c0,c1,c2,c3;
    int width, height;

    Camera(glm::vec3 eye_, glm::vec3 c0_, glm::vec3 c1_, glm::vec3 c2_, glm::vec3 c3_, int width_, int height_)
        : eye(eye_), c0(c0_), c1(c1_), c2(c2_), c3(c3_), width(width_), height(height_), mt(std::random_device()()), dist(0.0f,1.0f) {}

    std::vector<Ray> generateRays(int x, int y, int amount) const {
        std::vector<Ray> rays;
        rays.reserve(amount);
        for (int i = 0; i < amount; ++i) {
            float u = (x + dist(mt)) / static_cast<float>(width);
            float v = (y + dist(mt)) / static_cast<float>(height);
            glm::vec3 pixel = c0 + u * (c1 - c0) + v * (c3 - c0);
            rays.emplace_back(eye, glm::normalize(pixel - eye));
        }
        return rays;
    }

private:

    mutable std::mt19937 mt;
    mutable std::uniform_real_distribution<float> dist;

};

#endif //CAMERA_H
