#include "RayTracer.h"
#include <glm/glm.hpp>
#include <cmath>

static const float EPS = 1e-3f;
static const int MAX_DEPTH = 5;

// ==================================================
// Step 7 – Phase 2: Free Camera Ray Generation
// ==================================================
Ray generateRayPhase2(const Scene& scene,int i, int j,int width, int height) {
    // Camera basis
    glm::vec3 Vto    = glm::normalize(scene.Vto);
    glm::vec3 Vup    = glm::normalize(scene.Vup);
    glm::vec3 Vright = glm::normalize(glm::cross(Vto, Vup));

    // Re-orthogonalize Vup
    Vup = glm::normalize(glm::cross(Vright, Vto));

    // Screen center
    glm::vec3 screenCenter =scene.eye + scene.screenDist * Vto;

    // Pixel size
    float pixelWidth  = scene.screenWidth  / width;
    float pixelHeight = scene.screenHeight / height;

    // Top-left of screen
    glm::vec3 topLeft =screenCenter + 0.5f * scene.screenHeight * Vup - 0.5f * scene.screenWidth  * Vright;

    // Pixel position
    glm::vec3 pixelPos =topLeft + (i + 0.5f) * pixelWidth  * Vright - (j + 0.5f) * pixelHeight * Vup;

    Ray ray;
    ray.origin    = scene.eye;
    ray.direction = glm::normalize(pixelPos - scene.eye);
    return ray;
}


// ==================================================
// Step 7 – Reflection
// ==================================================
glm::vec3 traceReflection(const Ray& ray,const HitInfo& hit,const Scene& scene,int depth) {
    if (depth >= MAX_DEPTH)
        return glm::vec3(0.0f);

    glm::vec3 N = glm::normalize(hit.normal);

    if (glm::dot(N, ray.direction) > 0.0f)
        N = -N;

    glm::vec3 I = glm::normalize(ray.direction);
    glm::vec3 R = glm::reflect(I, N);

    Ray reflectedRay;
    reflectedRay.origin    = hit.position + EPS * N;
    reflectedRay.direction = glm::normalize(R);
    return traceRay(reflectedRay, scene, depth + 1);
}