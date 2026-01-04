#include "RayTracer.h"
#include <cmath>

static const float ETA_AIR   = 1.0f;
static const float ETA_GLASS = 1.5f;
static const float EPS = 1e-3f;
static const int MAX_DEPTH = 5;

// --------------------------------------------------
// Compute refraction direction using Snell's law
// --------------------------------------------------
bool refractRay(
    const glm::vec3& I,   // incoming direction (normalized)
    const glm::vec3& N,   // surface normal (normalized, facing against I)
    float etaI,
    float etaT,
    glm::vec3& T          // refracted direction (output)
) {

    float cosI = glm::dot(-I, N);
    float eta  = etaI / etaT;
    float k = 1.0f - eta * eta * (1.0f - cosI * cosI);

    if (k < 0.0f)
        return false; // Total internal reflection

    T = eta * I + (eta * cosI - std::sqrt(k)) * N;
    return true;
}

// --------------------------------------------------
// Trace transparent object
// --------------------------------------------------
glm::vec3 traceTransparency(const Ray& ray,const HitInfo& hit,const Scene& scene,int depth) {
    if (depth >= MAX_DEPTH)
        return glm::vec3(0.0f);

    glm::vec3 I = glm::normalize(ray.direction);
    glm::vec3 N = glm::normalize(hit.normal);

    float etaI = ETA_AIR;
    float etaT = ETA_GLASS;

    // Ray is inside the object
    if (glm::dot(I, N) > 0.0f) {
        N = -N;
        std::swap(etaI, etaT);
    }

    glm::vec3 T;

    if (!refractRay(I, N, etaI, etaT, T)) {
        // Total internal reflection → reflect
        glm::vec3 R = glm::reflect(I, N);
        Ray reflectedRay;
        reflectedRay.origin = hit.position + EPS * N;
        reflectedRay.direction = glm::normalize(R);
        return traceRay(reflectedRay, scene, depth + 1);
    }

    Ray refractedRay;
    refractedRay.origin = hit.position + EPS * T;
    refractedRay.direction = glm::normalize(T);
    return traceRay(refractedRay, scene, depth + 1);
}