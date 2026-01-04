#include "RayTracer.h"
#include <fstream>
#include <sstream>
#include <iostream>
#include <vector>

bool loadSceneFromFile(const std::string& filename, Scene& scene) {
    std::ifstream file(filename);
    if (!file.is_open()) return false;

    std::string line;
    std::vector<Material> tempMaterials;
    std::vector<glm::vec3> tempIntensities;
    std::vector<std::pair<glm::vec3, float>> tempSpotData;

    while (std::getline(file, line)) {
        if (line.empty() || line[0] == '#') continue;
        std::stringstream ss(line);
        char key; ss >> key;

        if (key == 'e') { ss >> scene.eye.x >> scene.eye.y >> scene.eye.z >> scene.screenDist; }

        else if (key == 'u') { ss >> scene.Vup.x >> scene.Vup.y >> scene.Vup.z >> scene.screenHeight; }

        else if (key == 'f') { ss >> scene.Vto.x >> scene.Vto.y >> scene.Vto.z >> scene.screenWidth; }

        else if (key == 'a') { float r,g,b,w; ss >> r >> g >> b >> w; scene.ambientLight = glm::vec3(r,g,b); }

        else if (key == 'd') {
            float x,y,z,w; ss >> x >> y >> z >> w;
            Light L; 
            L.direction = glm::normalize(glm::vec3(x,y,z));
            L.type = (w == 0.0f) ? DIRECTIONAL : SPOT;
            scene.lights.push_back(L);
        }

        else if (key == 'p') {
            float x,y,z,cutoff; ss >> x >> y >> z >> cutoff;
            tempSpotData.push_back({glm::vec3(x,y,z), cutoff});
        }

        else if (key == 'i') {
            float r,g,b,w; ss >> r >> g >> b >> w;
            tempIntensities.push_back(glm::vec3(r,g,b));
        }

        else if (key == 'o' || key == 'r' || key == 't') {
            float x,y,z,w; ss >> x >> y >> z >> w;
            Object obj;
            obj.behavior = (key == 'r') ? REFLECTIVE : (key == 't') ? TRANSPARENT : NORMAL;
            if (w > 0.0f) { 
                obj.type = SPHERE; 
                obj.center = glm::vec3(x,y,z); 
                obj.radius = w; 
            }
            else { 
                obj.type = PLANE; 
                glm::vec3 n(x,y,z);
                float len = glm::length(n);
                obj.normal = n / len;
                obj.d = w / len;
            }
            scene.objects.push_back(obj);
        }

        else if (key == 'c') {
            float r,g,b,n; ss >> r >> g >> b >> n;
            Material m; m.Ka = m.Kd = glm::vec3(r,g,b); 
            m.Ks = glm::vec3(0.7f); 
            m.shininess = n;
            tempMaterials.push_back(m);
        }
    }

    size_t spotIdx = 0;
    for(size_t i=0; i<scene.lights.size(); i++) {
        if(i < tempIntensities.size()) scene.lights[i].intensity = tempIntensities[i];
        if(scene.lights[i].type == SPOT && spotIdx < tempSpotData.size()) {
            scene.lights[i].position = tempSpotData[spotIdx].first;
            scene.lights[i].cutoffCos = tempSpotData[spotIdx].second;
            spotIdx++;
        }
    }

    for(size_t i=0; i<scene.objects.size() && i < tempMaterials.size(); i++) {
        scene.objects[i].material = tempMaterials[i];
    }
    return true;

}

