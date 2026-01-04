#include "RayTracer.h"
#include <cmath>

static const float EPS = 1e-3f;
static const int MAX_DEPTH = 5;

glm::vec3 traceReflection(const Ray& ray, const HitInfo& hit, const Scene& scene, int depth);
glm::vec3 traceTransparency(const Ray& ray, const HitInfo& hit, const Scene& scene, int depth);

glm::vec3 traceRay(const Ray& ray, const Scene& scene, int depth)
{
    if (depth >= MAX_DEPTH)
        return glm::vec3(0.0f);

    HitInfo hit = intersectScene(ray, scene);

    // Background = black ONLY if nothing was hit
    if (!hit.hit)
        return glm::vec3(0.0f);

    const Object& obj = scene.objects[hit.objectIndex];

    // ---------- Reflective ----------
    if (obj.behavior == REFLECTIVE) {
        glm::vec3 N = glm::normalize(hit.normal);
        glm::vec3 I = glm::normalize(ray.direction);

        if (glm::dot(I, N) > 0.0f)
            N = -N;

        glm::vec3 R = glm::reflect(I, N);

        Ray reflectedRay;
        reflectedRay.origin    = hit.position + EPS * N;   // IMPORTANT
        reflectedRay.direction = glm::normalize(R);

        return traceRay(reflectedRay, scene, depth + 1);

    }

    // ---------- Transparent (spheres only) ----------
    if (obj.behavior == TRANSPARENT && obj.type == SPHERE) {
        return traceTransparency(ray, hit, scene, depth);
    }

    // ---------- Normal object ----------
    return phongShading(hit, scene, ray);
}
