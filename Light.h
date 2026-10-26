//
// Created by Samuel Swahn Rasch on 2026-10-08.
//
#pragma once
#ifndef LIGHT_H
#define LIGHT_H

#include <random>
#include <glm/glm.hpp>
#include "Triangle.h"
#include "Material.h"

struct PointLight {
    glm::vec3 position;
    glm::vec3 intensity;
};


struct AreaLight {
    float intensity;
    mutable Triangle tri1, tri2;

    /*v0.......v1
     * .
     * .
     * .
     * v2.......v3
     */

    AreaLight(float intensity, glm::vec3 v0, glm::vec3 v1, glm::vec3 v2, glm::vec3 v3 )
        : intensity(intensity), tri1(Triangle(v0, v2, v1, Material(glm::vec3{0.8f,0.8f,0.6f},Material::MaterialType::LightSource))),
        tri2(Triangle(v2, v3, v1, Material(glm::vec3{0.8f,0.8f,0.6f},Material::MaterialType::LightSource))) { }

    glm::vec3 getRandomPoint() const {
        //tri1 or tri2?
        int tri_index = std::rand() %2;
        Triangle* tri;
        if (tri_index == 0) {
            tri = &tri1;
        }
        else {
            tri = &tri2;
        }
        std::mt19937 rng{std::random_device{}()};
        std::uniform_real_distribution<float> dist(0.0f, 1.0f);
        float s = dist(rng), t = dist(rng);
        if (s+t > 1.0f) {
            s=1.0f-s;
            t=1.0f-t;
        }
        return tri->v0 + s*(tri->v1 - tri->v0) + t*(tri->v2 - tri->v0);
    }

    float area() const {
        return tri1.area() + tri2.area();
    }
};

#endif //LIGHT_H
