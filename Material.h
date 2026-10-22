//
// Created by Samuel Swahn Rasch on 2026-10-08.
//


#pragma once
#ifndef MATERIAL_H
#define MATERIAL_H
#include "glm/glm.hpp"

struct Material {
    glm::vec3 color;
    bool mirror = false;
    glm::vec3 emission{0.0f};
};
#endif //MATERIAL_H
