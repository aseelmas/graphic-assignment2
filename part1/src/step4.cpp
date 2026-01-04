#include "RayTracer.h"
#include <cmath>
#include <algorithm>

// --------------------------------------------------
// Sphere intersection
// --------------------------------------------------
bool intersectSphere(const Ray& ray,const glm::vec3& center,float radius,float& tHit) {
    // משוואה ריבועית לפי המצגת: (P-C)^2 - R^2 = 0
    glm::vec3 oc = ray.origin - center;

    float a = glm::dot(ray.direction, ray.direction);
    float b = 2.0f * glm::dot(oc, ray.direction);
    float c = glm::dot(oc, oc) - radius * radius;
    float discriminant = b * b - 4.0f * a * c;

    if (discriminant < 0.0f)
        return false;

    float sqrtD = std::sqrt(discriminant);

    // לוקחים את ה-t הקרוב ביותר שחיובי (מעל סף שגיאה נומרית)
    float t1 = (-b - sqrtD) / (2.0f * a);
    float t2 = (-b + sqrtD) / (2.0f * a);

    if (t1 > 0.001f) {
        tHit = t1;
        return true;
    }

    if (t2 > 0.001f) {
        tHit = t2;
        return true;
    }
    return false;
}

// --------------------------------------------------
// Scene intersection
// --------------------------------------------------
HitInfo intersectScene(const Ray& ray, const Scene& scene) {
    HitInfo closestHit;
    closestHit.hit = false;
    closestHit.t = 1e30f; // אתחול למרחק אינסופי

    for (int i = 0; i < (int)scene.objects.size(); i++) {
        const Object& obj = scene.objects[i];
        float t = -1.0f;
        glm::vec3 currentNormal;
        if (obj.type == SPHERE) {
            if (intersectSphere(ray, obj.center, obj.radius, t)) {
                if (t < closestHit.t) {
                    currentNormal = glm::normalize((ray.origin + t * ray.direction) - obj.center);
                }
            }
        } 
        else if (obj.type == PLANE) {
            // נוסחת חיתוך מישור: t = -(N*O + d) / (N*D) 
            glm::vec3 N = obj.normal; 
            float denom = glm::dot(N, ray.direction);

            // בודקים שהקרן לא מקבילה למישור
            if (std::abs(denom) > 1e-6f) {
                t = -(glm::dot(N, ray.origin) + obj.d) / denom;
                if (t > 0.001f && t < closestHit.t) {
                    // וודוא שהנורמל תמיד פונה נגד כיוון הקרן (עבור תאורה נכונה)
                    currentNormal = (denom > 0.0f) ? -N : N;
                } else {

                    t = -1.0f; // לא חיתוך תקף
                }
            }
        }
        // עדכון האובייקט הקרוב ביותר שנמצא עד כה
        if (t > 0.001f && t < closestHit.t) {
            closestHit.hit = true;
            closestHit.t = t;
            closestHit.objectIndex = i;
            closestHit.position = ray.origin + t * ray.direction;
            closestHit.normal = currentNormal;
        }
    }
    return closestHit;
}