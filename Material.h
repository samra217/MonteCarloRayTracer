//
// Created by Samuel Swahn Rasch on 2026-10-08.
//


#pragma once
#ifndef MATERIAL_H
#define MATERIAL_H
#include "glm/glm.hpp"

struct Material {
    glm::vec3 color;
    enum MaterialType {Lambertian, Mirror};
    MaterialType type;

    Material(const glm::vec3& color, MaterialType type) : color(color), type(type) {};
};





#endif //MATERIAL_H
