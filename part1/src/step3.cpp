#include "RayTracer.h"
#include <glm/glm.hpp>

Ray generateRayPhase1(
    const Scene& scene,
    int i, int j,
    int width, int height

) {
    // Normalized screen coordinates in [-1, 1]
    float x = -1.0f + 2.0f * (i + 0.5f) / width;
    float y = -1.0f + 2.0f * (j + 0.5f) / height;

    // Screen lies on z = 0 (Phase 1 definition)
    glm::vec3 pixel(x, y, 0.0f);
    
    Ray ray;
    ray.origin = scene.eye;
    ray.direction = glm::normalize(pixel - scene.eye);
    return ray;
}
