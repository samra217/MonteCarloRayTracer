//
// Created by Samuel Swahn Rasch on 2026-10-08.
//
#pragma once
#ifndef LIGHT_H
#define LIGHT_H

#include <glm/glm.hpp>

struct PointLight {
    glm::vec3 position;
    glm::vec3 intensity;
};

#endif //LIGHT_H
