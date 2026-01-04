#include "RayTracer.h"
#include <cmath>
#include <algorithm>

// --------------------------------------------------
// Checkerboard helper 
// --------------------------------------------------
float checkerboardFactor(const glm::vec3& p) {
    float scale = 0.5f;
    int x = (int)std::floor(p.x / scale);
    int y = (int)std::floor(p.y / scale);
    return ((x + y) & 1) ? 0.4f : 1.0f; 
}

bool spotlightPassesCutoff(
    const Light& light,
    const glm::vec3& point
) {
    glm::vec3 LtoP = glm::normalize(point - light.position); // light → point
    glm::vec3 D    = glm::normalize(light.direction);
    return glm::dot(LtoP, D) >= light.cutoffCos;
}


// --------------------------------------------------
// Compute Only Specular (לשימוש במראות ב-traceRay)
// --------------------------------------------------
glm::vec3 computeOnlySpecular(const HitInfo& hit, const Scene& scene, const Ray& ray)
{
    const Object& obj = scene.objects[hit.objectIndex];

    glm::vec3 N = glm::normalize(hit.normal);
    glm::vec3 V = glm::normalize(-ray.direction);

    glm::vec3 result(0.0f);

    for (const Light& light : scene.lights) {
        glm::vec3 L;

        if (light.type == DIRECTIONAL) {
            L = glm::normalize(-light.direction);
        } else {
            // cutoff (IMPORTANT)
            if (!spotlightPassesCutoff(light, hit.position))continue;

            L = glm::normalize(light.position - hit.position); // point -> light
        }

        if (isInShadow(hit.position, hit.normal, light, scene, hit.objectIndex))continue;

        float nDotL = glm::dot(N, L);
        if (nDotL <= 0.0f) continue;
 
        glm::vec3 R = glm::reflect(-L, N);
        float rDotV = glm::max(glm::dot(R, V), 0.0f);

        result += light.intensity * obj.material.Ks * std::pow(rDotV, obj.material.shininess);
    }
    return result;
}




// --------------------------------------------------
// Phong shading (עבור אובייקטים רגילים 'o')
// --------------------------------------------------
glm::vec3 phongShading(
    const HitInfo& hit,
    const Scene& scene,
    const Ray& ray)
{
    const Object& obj = scene.objects[hit.objectIndex];
    const Material& mat = obj.material;

    glm::vec3 N = glm::normalize(hit.normal); 
    glm::vec3 V = glm::normalize(-ray.direction);

    // Ambient
    glm::vec3 ambient = scene.ambientLight * mat.Ka;

    if (obj.type == PLANE)
       ambient *= checkerboardFactor(hit.position);

    glm::vec3 color = ambient;

    for (const Light& light : scene.lights) {
        glm::vec3 L;
        if (light.type == DIRECTIONAL) {
            L = glm::normalize(-light.direction);
        } else { 
            if (!spotlightPassesCutoff(light, hit.position))continue;
            
            L = glm::normalize(light.position - hit.position);
        }

        // Hard shadow
        if (isInShadow(hit.position, hit.normal,light, scene, hit.objectIndex)) continue;

        float nDotL = glm::dot(N, L);
        if (nDotL <= 0.0f) continue;

        // Diffuse
        glm::vec3 diffuse = mat.Kd * nDotL;
        if (obj.type == PLANE)
           diffuse *= checkerboardFactor(hit.position);

        // Specular
        glm::vec3 R = glm::reflect(-L, N);
        float rDotV = glm::max(glm::dot(R, V), 0.0f);
        glm::vec3 specular = mat.Ks * std::pow(rDotV, mat.shininess);

        if (obj.type == PLANE)
            specular *= 1.3f;

        color += light.intensity * (diffuse + specular);
     }

    return glm::clamp(color, 0.0f, 1.0f);
}