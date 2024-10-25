#ifndef EFFECT_SCENE_DATA_H
#define EFFECT_SCENE_DATA_H

#include "glm/mat4x4.hpp"
#include "glm/vec4.hpp"

struct GPUSceneData {
    glm::mat4 view;
    glm::mat4 proj;
    glm::mat4 viewproj;
    glm::vec4 ambientColor;
    glm::vec4 sunlightDirection; // w for sun power
    glm::vec4 sunlightColor;
};

#endif
