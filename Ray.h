//
// Created by Samuel Swahn Rasch on 2026-10-07.
//
#ifndef RAY_H
#define RAY_H
#include "glm/glm.hpp"




class Ray {
public:
    Ray(glm::vec3 origin_, glm::vec3 direction_,  const Ray* prevRay = nullptr, bool isShadow = false) : origin(origin_), direction(direction_), prevRay(prevRay), isShadow(isShadow) {}



    glm::vec3 at(float t) const {
        return origin + direction * t;
    }

    glm::vec3 getOrigin() const { return origin; };
    glm::vec3 getDirection() const { return direction; };



private:
    glm::vec3 origin;
    glm::vec3 direction;
    const Ray* prevRay;
    bool isShadow;


};



#endif //RAY_H
