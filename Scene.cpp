//
// Created by Samuel Swahn Rasch on 2026-10-08.
//

#include "Scene.h"



bool Scene::intersect(const Ray& r, HitRecord& hit) const {
    hit.t = INFINITY;
    for (const Triangle& tri : triangles) {
        float t = tri.intersect(r);
        if (t < hit.t) {
            hit.t = t;
            hit.normal = tri.normal;
            hit.material_index = tri.material_index;
        }
    }
    if (hit.t == INFINITY) return false;
    hit.point = r.at(hit.t);
    return true;
}
