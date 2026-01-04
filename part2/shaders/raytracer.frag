#version 300 es
precision highp float;
precision highp int;

struct Camera {
    vec3 pos;
    vec3 forward;
    vec3 right;
    vec3 up;
};

struct Plane {
    vec3 point;
    vec3 normal;
    vec3 color;
};

struct Sphere {
    vec3 center;
    float radius;
    vec3 color;
    int type; // 0: opaque, 1: reflective, 2: refractive
};

struct Light {
    vec3 position;
    vec3 direction;
    vec3 color;
    float shininess;
    float cutoff; // if > 0.0 then spotlight else directional light
};

struct HitInfo {
    vec3 rayOrigin;
    vec3 rayDir;
    float t;
    vec3 baseColor;
    int inside; // 1 if inside the sphere, 0 otherwise
    vec3 hitPoint;
    vec3 normal;
    int type; // 0: diffuse, 1: reflective
};

const int TYPE_DIFFUSE = 0;
const int TYPE_REFLECTIVE = 1;
const int TYPE_REFRACTIVE = 2;

const int MAX_SPHERES = 16;
const int MAX_LIGHTS = 4;
const int MAX_DEPTH = 5;

in vec2 vUV;
out vec4 FragColor;

uniform float uTime;
uniform ivec2 uResolution; // width and height of canvas


uniform Camera cam;
uniform Sphere uSpheres[MAX_SPHERES];
uniform int uNumSpheres;

uniform Light uLights[MAX_LIGHTS];
uniform int uNumLights;

uniform Plane uPlane;

HitInfo gHit;

vec3 checkerboardColor(vec3 rgbColor, vec3 hitPoint) {
    // Checkerboard pattern
    float scaleParameter = 2.0;
    float checkerboard = 0.0;
    if (hitPoint.x < 0.0) {
    checkerboard += floor((0.5 - hitPoint.x) / scaleParameter);
    }
    else {
    checkerboard += floor(hitPoint.x / scaleParameter);
    }
    if (hitPoint.z < 0.0) {
    checkerboard += floor((0.5 - hitPoint.z) / scaleParameter);
    }
    else {
    checkerboard += floor(hitPoint.z / scaleParameter);
    }
    checkerboard = (checkerboard * 0.5) - float(int(checkerboard * 0.5));
    checkerboard *= 2.0;
    if (checkerboard > 0.5) {
    return 0.5 * rgbColor;
    }
    return rgbColor;
}

/* scales UV coordinates based on resolution
 * uv given uv are [0, 1] range
 * returns new coordinates where y range [-1, 1] and x scales according to window resolution
 */
vec2 scaleUV(vec2 uv) {
    // uv in [0,1] → center to [-1,1]
    vec2 p = uv * 2.0 - 1.0;

    float aspect = float(uResolution.x) / float(uResolution.y);
    p.x *= aspect;

    return p;
}

// replace int to your hit data type
int intersectScene(vec3 rayOrigin, vec3 rayDir) {

    gHit.t = 1e20;
    gHit.type = -1;

    // ---------- Spheres ----------
    for (int i = 0; i < MAX_SPHERES; i++) {
        if (i >= uNumSpheres) break;

        Sphere s = uSpheres[i];

        vec3 oc = rayOrigin - s.center;
        float b = dot(oc, rayDir);
        float c = dot(oc, oc) - s.radius * s.radius;
        float disc = b*b - c;

        if (disc < 0.0) continue;

        float t = -b - sqrt(disc);
        if (t > 0.001 && t < gHit.t) {
            gHit.t = t;
            gHit.hitPoint = rayOrigin + t * rayDir;
            gHit.normal = normalize(gHit.hitPoint - s.center);
            gHit.baseColor = s.color;
            gHit.type = s.type;
        }
    }

    // ---------- Plane ----------
    float denom = dot(rayDir, uPlane.normal);
    if (abs(denom) > 1e-6) {
        float t = dot(uPlane.point - rayOrigin, uPlane.normal) / denom;
        if (t > 0.001 && t < gHit.t) {
            gHit.t = t;
            gHit.hitPoint = rayOrigin + t * rayDir;
            gHit.normal = uPlane.normal;
            gHit.baseColor = checkerboardColor(uPlane.color, gHit.hitPoint);
            gHit.type = TYPE_DIFFUSE;
        }
    }

    return (gHit.t < 1e19) ? 1 : 0;
}


// replace int to your hit data type
vec3 calcColor(int hit) {

    if (hit == 0) {
        // Background
        return vec3(0.6, 0.7, 0.9);
    }

    vec3 N = normalize(gHit.normal);
    vec3 V = normalize(-gHit.rayDir);

    vec3 color = 0.1 * gHit.baseColor; // ambient

    for (int i = 0; i < MAX_LIGHTS; i++) {
        if (i >= uNumLights) break;

        Light light = uLights[i];

        vec3 L;
        float attenuation = 1.0;

        // Directional light
        if (light.cutoff <= 0.0) {
            L = normalize(-light.direction);
        }
        // Spotlight
        else {
            vec3 toLight = light.position - gHit.hitPoint;
            L = normalize(toLight);

            float cosTheta = dot(normalize(light.direction), -L);
            if (cosTheta < light.cutoff) continue;

            attenuation = cosTheta;
        }

        // Diffuse
        float diff = max(dot(N, L), 0.0);
        vec3 diffuse = diff * gHit.baseColor * light.color;

        // Specular
        vec3 R = reflect(-L, N);
        float spec = pow(max(dot(V, R), 0.0), light.shininess);
        vec3 specular = spec * light.color;

        color += attenuation * (diffuse + specular);
    }

    return clamp(color, 0.0, 1.0);
}



void main() {
    vec2 uv = scaleUV(vUV);

    vec3 rayDir = normalize(cam.forward + uv.x * cam.right + uv.y * cam.up);

    gHit.rayOrigin = cam.pos;
    gHit.rayDir = rayDir;

    int hit = intersectScene(cam.pos, rayDir);
    vec3 color = calcColor(hit);

    FragColor = vec4(color, 1.0);
}


