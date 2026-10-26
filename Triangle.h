//
// Created by Samuel Swahn Rasch on 2026-10-08.
//
#ifndef TRIANGLE_H
#define TRIANGLE_H

#include "glm/glm.hpp"
#include "Ray.h"
struct Triangle {
    glm::vec3 v0,v1,v2;
    glm::vec3 normal;
    Material material;


    /* ..........v2
     * .         .
     * .         .
     * .v0.......v1
     */

    Triangle(glm::vec3 a, glm::vec3 b, glm::vec3 c, const Material& mat)
     : v0(a), v1(b), v2(c),
       normal(glm::normalize(glm::cross(b - a, c - a))),
       material(mat) {}

    float intersect(const Ray& ray) const {
        //Möler-Trumbore ray-triangle intersect
        float eps = 1e-8;
        glm::vec3 edge1, edge2;
        edge1 = v1 - v0;
        edge2 = v2 - v0;
        glm::vec3 h = glm::cross(ray.getDirection(), edge2);
        float a = glm::dot(edge1, h);
        if (-eps < a && a < eps) {
            return NAN;
        }
        float f = 1.0f/a;
        glm::vec3 s = ray.getOrigin() -v0;
        float u = f*glm::dot(s,h);
        if (u < 0.0 || u > 1.0) {
            return NAN;
        }
        glm::vec3 q = glm::cross(s, edge1);
        float v = f*glm::dot(ray.getDirection(), q);
        if (v < 0.0 || u + v > 1.0) {
            return NAN;
        }
        float t = f*glm::dot(edge2, q);
        return t < eps ? NAN : t;

    }

    float area() const {
        return 0.5f * glm::length(glm::cross(v1 - v0, v2 - v0));
    }

};


#endif //TRIANGLE_H
