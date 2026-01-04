#include "RayTracer.h"
#include <cmath>

static const float EPS = 1e-3f;

bool isInShadow(const glm::vec3& point,const glm::vec3& normal,const Light& light,const Scene& scene,int selfIndex){
    glm::vec3 lightDir;
    float maxDist = 1e30f;

    // ---------- Directional ----------
    if (light.type == DIRECTIONAL) {
        lightDir = glm::normalize(-light.direction);
        maxDist  = 1e30f; // infinity-ish
    }
    // ---------- Spotlight ----------
    else {
        // (1) Cutoff test FIRST (hard cutoff)
        // glm::vec3 L = glm::normalize(point - light.position);     // from light -> point
        // float cosTheta = glm::dot(glm::normalize(light.direction), L);
        // if (cosTheta < light.cutoffCos)
        //     return true; // outside cone => Si=0 (occluded)  (like the working code) :contentReference[oaicite:1]{index=1}

        // (2) Shadow ray direction to the light
        if (!spotlightPassesCutoff(light, point))return true;
        glm::vec3 toLight = light.position - point;                          // point -> light
        maxDist = glm::length(toLight);
        lightDir = glm::normalize(toLight);
    }

    // IMPORTANT: offset along lightDir (not normal)
    // This reduces false "plane hits" near edges/corners.
    Ray shadowRay;
    glm::vec3 offsetDir =(glm::dot(normal, lightDir) > 0.0f) ? normal : -normal;
    shadowRay.origin    = point + EPS * offsetDir;
    shadowRay.direction = lightDir;

    // Find nearest blocker t
    float nearestT = 1e30f;
    bool  blocked  = false;

    for (int i = 0; i < (int)scene.objects.size(); i++) {
        if (i == selfIndex) continue;

        const Object& obj = scene.objects[i];

        if (obj.type == SPHERE) {
            glm::vec3 oc = shadowRay.origin - obj.center;
            float a = glm::dot(shadowRay.direction, shadowRay.direction);
            float b = 2.0f * glm::dot(oc, shadowRay.direction);
            float c = glm::dot(oc, oc) - obj.radius * obj.radius;
            float disc = b*b - 4*a*c;
            if (disc < 0.0f) continue;

            float s = std::sqrt(disc);
            float t1 = (-b - s) / (2.0f * a);
            float t2 = (-b + s) / (2.0f * a);

            float t = (t1 > EPS) ? t1 : ((t2 > EPS) ? t2 : 1e30f);
            if (t > EPS && t < nearestT) { nearestT = t; blocked = true; }
        }
        else if (obj.type == PLANE) {
            glm::vec3 Np = glm::normalize(obj.normal);
            float denom = glm::dot(Np, shadowRay.direction);
            if (std::fabs(denom) < 1e-6f) continue;

            float t = -(glm::dot(Np, shadowRay.origin) + obj.d) / denom;
            if (t > EPS && t < nearestT) { nearestT = t; blocked = true; }
        }
    }

    if (!blocked) return false;

    // Directional: any blocker is enough
    if (light.type == DIRECTIONAL)
        return true;

    // Spotlight: blocker must be before the light
    return nearestT < maxDist;
}
