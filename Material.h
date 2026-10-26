//
// Created by Samuel Swahn Rasch on 2026-10-08.
//


#pragma once
#ifndef MATERIAL_H
#define MATERIAL_H
#include "glm/glm.hpp"
#include "glm/gtc/constants.hpp"

struct Material {
    glm::vec3 color;
    enum MaterialType {Lambertian, Mirror, LightSource};
    MaterialType type;
    float rho; //reflection coefficient 0..1 (1 for perfect mirrors)

    Material(const glm::vec3& color, MaterialType type, float rho = 1) : color(color), type(type), rho(rho) {};

    glm::vec3 sampleDiffuse(const glm::vec3& normal, float xi, float yi) const {
        float phi = 2.0f * glm::pi<float>() * xi;
        return toWorld({std::sqrt(1.0f-yi) * std::cos(phi), std::sqrt(1.0f-yi) * std::sin(phi), std::sqrt(yi)}, normal);
    }

    glm::vec3 toWorld(const glm::vec3& l, const glm::vec3& n) const {
        glm::vec3 T{0.0f}, B{0.0f};
        if (n.z < -0.999f) {
            T = {0.0f,-1.0f,0.0f};
            B = {-1.0f,0.0f,0.0f};
        }
        else {
            float a = 1/(1+n.z), b = -n.x*n.y*a;
            T = {1-glm::pow(n.x,2)*a,b,-n.x};
            B = {b, 1-glm::pow(n.y,2)*a,-n.y};
        }
        return l.x*T+l.y*B+l.z*n;
    }
};





#endif //MATERIAL_H
