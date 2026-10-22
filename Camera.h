//
// Created by Samuel Swahn Rasch on 2026-10-08.
//

#ifndef CAMERA_H
#define CAMERA_H
#include <glm/glm.hpp>

#include "Ray.h"

class Camera {
    public:
    glm::vec3 eye;
    glm::vec3 c0,c1,c2,c3;
    int width, height;
    Ray generateRay(int x, int y) const {
        float u = (x + 0.5f) / static_cast<float>(width);    // 0.5f puts the ray in the middle of the pixel
        float v = (y + 0.5f) / static_cast<float>(height);
        glm::vec3 pixel = c0 + u * (c1 - c0) + v * (c3 - c0);
        return Ray({eye, pixel - eye, RayType::CAMERA});
    }
};

#endif //CAMERA_H
