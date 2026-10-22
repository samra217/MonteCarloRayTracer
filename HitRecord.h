//
// Created by Samuel Swahn Rasch on 2026-10-08.
//

#ifndef HITRECORD_H
#define HITRECORD_H
#include <glm/vec3.hpp>

struct HitRecord {
    float t;
    glm::vec3 point;
    glm::vec3 normal;
    const Material* material;
};

#endif //HITRECORD_H
