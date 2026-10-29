//
// Created by Samuel Swahn Rasch on 2026-10-08.
//

#ifndef HITRECORD_H
#define HITRECORD_H
#include <glm/vec3.hpp>
#include <optional>

struct HitRecord {
    float t;
    glm::vec3 point;
    glm::vec3 normal;
    const Material* material;
    std::optional<float> light_intensity;
};

#endif //HITRECORD_H
