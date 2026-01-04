#pragma once
#include <glm/glm.hpp>
#include <vector>
#include <string>

// ---------- Structs ----------
struct Ray {
    glm::vec3 origin;
    glm::vec3 direction;
};

struct HitInfo {
    bool hit = false;
    float t = 0.0f;
    glm::vec3 position;
    glm::vec3 normal;
    int objectIndex = -1;
};

struct Material {
    glm::vec3 Ka = glm::vec3(0.1f);
    glm::vec3 Kd = glm::vec3(0.7f);
    glm::vec3 Ks = glm::vec3(0.7f);
    float shininess = 32.0f;
};

enum ObjectType { SPHERE, PLANE };

enum ObjectBehavior { NORMAL, REFLECTIVE, TRANSPARENT };

struct Object {
    ObjectType type;
    ObjectBehavior behavior;
    glm::vec3 center;
    float radius;
    glm::vec3 normal;
    float d;
    Material material;
};

enum LightType { DIRECTIONAL, SPOT };

struct Light {
    LightType type;
    glm::vec3 intensity;
    glm::vec3 direction;
    glm::vec3 position;
    float cutoffCos;
};

struct Scene {
    glm::vec3 eye;
    glm::vec3 ambientLight;
    // ---- Phase 2 camera data (stored, not used in step 2) ----
    glm::vec3 Vto;
    glm::vec3 Vup;
    float screenDist = 0.0f;
    float screenWidth = 0.0f;
    float screenHeight = 0.0f;
    std::vector<Object> objects;
    std::vector<Light> lights;
};

// ============================================================
// Step 2 – Scene loader
// ============================================================
bool loadSceneFromFile(const std::string&, Scene&);

// ============================================================
// Step 3 – Phase 1 Camera
// ============================================================
Ray generateRayPhase1(
    const Scene& scene,
    int i, int j,
    int width, int height
);

// ============================================================
// Step 4 – Intersections
// ============================================================
HitInfo intersectScene(const Ray&, const Scene&);

// ============================================================
// Step 5 – Phong lighting
// ============================================================
float checkerboardFactor(const glm::vec3& p);

bool spotlightPassesCutoff(
    const Light& light,
    const glm::vec3& point
);


glm::vec3 computeOnlySpecular(const HitInfo& hit, const Scene& scene, const Ray& ray);

glm::vec3 phongShading(
    const HitInfo& hit,
    const Scene& scene,
    const Ray& ray
);

// ============================================================
// Step 6 – Shadows
// ============================================================
bool isInShadow(
    const glm::vec3& point,
    const glm::vec3& normal,
    const Light& light,
    const Scene& scene,
    int selfIndex
);

// ============================================================
// Step 7 – Reflection
// ============================================================
Ray generateRayPhase2(
    const Scene& scene,
    int i, int j,
    int width, int height
);

glm::vec3 traceReflection(
    const Ray& ray,
    const HitInfo& hit,
    const Scene& scene,
    int depth
);

// ============================================================
// Step 8 – Transparency (Refraction)
// ============================================================
glm::vec3 traceTransparency(
    const Ray& ray,
    const HitInfo& hit,
    const Scene& scene,
    int depth
);

// ============================================================
// Core ray tracer dispatcher
// ============================================================
glm::vec3 traceRay(
    const Ray& ray,
    const Scene& scene,
    int depth
);