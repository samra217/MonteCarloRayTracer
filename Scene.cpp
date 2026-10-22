//
// Created by Samuel Swahn Rasch on 2026-10-08.
//

#include "Scene.h"

#include "Sphere.h"


bool Scene::intersect(const Ray& r, HitRecord& hit) const {
    hit.t = INFINITY;
    for (const Triangle& tri : triangles) {
        float t = tri.intersect(r);
        if (t < hit.t) {
            hit.t = t;
            hit.point = r.at(t);
            hit.normal = tri.normal;
            hit.material = &tri.material;
        }
    }
    for (const Sphere& sphere : spheres) {
        float t = sphere.intersect(r);
        if ( t < hit.t) {
            hit.t = t;
            hit.point = r.at(t);
            hit.normal = glm::normalize(hit.point - sphere.center);
            hit.material = &sphere.material;
        }
    }
    if (hit.t == INFINITY) return false;
    hit.point = r.at(hit.t);
    return true;
}
