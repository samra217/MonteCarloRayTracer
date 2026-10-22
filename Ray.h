//
// Created by Samuel Swahn Rasch on 2026-10-07.
//
#ifndef RAY_H
#define RAY_H
#include "glm/glm.hpp"

enum RayType {
    LIGHT = 1,
    CAMERA = -1,
    SHADOW = 0
};

class Ray {
public:
    Ray() = delete;
    Ray(glm::vec3 origin_, glm::vec3 direction_, RayType type_) : origin(origin_), direction(direction_), type(type_) {}

    glm::vec3 at(float t) const {
        return origin + direction * t;
    }

    glm::vec3 getOrigin() const { return origin; };
    glm::vec3 getDirection() const { return direction; };


private:
    glm::vec3 origin;
    glm::vec3 direction;
    RayType type;

};



#endif //RAY_H
