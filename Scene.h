//
// Created by Samuel Swahn Rasch on 2026-10-08.
//

#ifndef SCENE_H
#define SCENE_H
#include <vector>
#include "Material.h"
#include "Triangle.h"
#include "Light.h"
#include "HitRecord.h"



class Scene {
public:
    std::vector<Material>   materials;
    std::vector<Triangle>   triangles;
    std::vector<PointLight> lights;

    bool intersect(const Ray& r, HitRecord& hit) const;  // closest hit
    bool occluded(const glm::vec3& from, const glm::vec3& to) const;  // shadow ray
};



#endif //SCENE_H
