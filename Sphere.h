//
// Created by samue on 2026-10-22.
//

#ifndef BDPT_SPHERE_H
#define BDPT_SPHERE_H
#include <glm/vec3.hpp>

#include "HitRecord.h"
#include "Ray.h"
#include <cmath>

struct Sphere {
    glm::vec3 center;
    float radius;
    Material material;

    Sphere(glm::vec3 position, float radius, const Material& material) : center(position), radius(radius), material(material) {};

    float intersect(const Ray& ray) const {
        //Geometric ray-sphere intersection. Returns nearest t or NAN
        float eps = 1e-8;
        glm::vec3 ray_origin = ray.getOrigin();
        glm::vec3 ray_direction = ray.getDirection();

        glm::vec3 L = center-ray_origin;
        float t_ca = glm::dot(L, ray_direction);
        float d2 = glm::dot(L,L) - std::pow(t_ca,2);
        if (d2 > std::pow(radius,2) ){
            return NAN;
        }
        float t_h = std::sqrt(std::pow(radius,2)-d2);
        float t_0 = t_ca -t_h;
        float t_1 = t_ca+t_h;

        if (t_1 < eps) {
            return NAN;
        }
        if (t_0 < eps) {
            return t_1;
        }
        return t_0;

    }

};

#endif //BDPT_SPHERE_H
