//
// Created by Samuel Swahn Rasch on 2026-10-08.
//

#include "Scene.h"

#include "Sphere.h"

constexpr float SAMPLES_PER_POINT = 5;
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
    for (const AreaLight& areaLight : lights) {
        float t1 = areaLight.tri1.intersect(r);
        float t2 = INFINITY;
        if (t1 < hit.t) {
            hit.t = t1;
            hit.point = r.at(t1);
            hit.normal = areaLight.tri1.normal;
            hit.material = &areaLight.tri1.material;
            hit.light_intensity = areaLight.intensity;
        }
        else {
            t2 = areaLight.tri2.intersect(r);
        }
        if (t2 < hit.t) {
            hit.t = t2;
            hit.point = r.at(t2);
            hit.normal = areaLight.tri2.normal;
            hit.material = &areaLight.tri2.material;
            hit.light_intensity = areaLight.intensity;
        }
    }
    if (hit.t == INFINITY) return false;
    return true;
}




glm::vec3 Scene::trace(const Ray& ray, int depth, bool countEmission) {
    HitRecord hit;
    if (!intersect(ray, hit))
        return glm::vec3(0.0f);                      // missed everything: black
    const Material mat = *hit.material;

    if (mat.type == Material::LightSource) {
        return countEmission ? *hit.light_intensity*mat.color : glm::vec3(0.0f);
    }



    if (mat.type == Material::Mirror) {
        if (depth > 8) {
            return glm::vec3(0.0f);
        }
        glm::vec3 reflected = glm::normalize(glm::reflect(ray.getDirection(), hit.normal));
        Ray reflectedRay{hit.point +1e-4f*hit.normal, reflected, &ray};
        return trace(reflectedRay, depth + 1);
    }

    thread_local std::mt19937 rng{std::random_device{}()};
    std::uniform_real_distribution<float> distribution(0.0f, 1.0f);
    glm::vec3 direct(0.0f);
    for (const AreaLight& light : lights) {
        glm::vec3 sum(0.0f);
        for (int i = 0; i < static_cast<int>(SAMPLES_PER_POINT); i++) {
            glm::vec3 toLight = light.getRandomPoint(rng) - hit.point;
            float dist = glm::length(toLight);
            glm::vec3 L = toLight / dist;

            float cosThetaSurf = glm::dot(hit.normal, L);
            float cosThetaLight = glm::dot(light.tri1.normal, -L);
            if (cosThetaSurf <= 0.0f || cosThetaLight <= 0.0f) continue;             // light is behind the surface

            Ray shadowRay(hit.point + 1e-4f * hit.normal, L, nullptr, true);
            HitRecord shadowHit;
            if (intersect(shadowRay, shadowHit) && shadowHit.t < dist -1e-3f)
                continue;                                // something blocks the light


            sum += (mat.color/glm::pi<float>()) * light.intensity * cosThetaSurf*cosThetaLight/(dist*dist);

        }
        direct+=sum*light.area()/SAMPLES_PER_POINT;
    }
    float rho = std::max(mat.color.r, std::max(mat.color.g, mat.color.b));
    rho = std::min(rho, 0.95f); //Make sure it always has a chance of being terminated, even tho a material can have color 1

    if (distribution(rng) > rho) {
        return direct;
    }
    glm::vec3 wo = mat.sampleDiffuse(hit.normal, distribution(rng), distribution(rng));
    Ray bounce{hit.point +1e-4f*hit.normal, wo, &ray};
    glm::vec3 indirect = mat.color* trace(bounce, depth, false)/rho;

    return direct + indirect;
}