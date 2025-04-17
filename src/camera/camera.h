#ifndef EFFECT_CAMERA_H
#define EFFECT_CAMERA_H

#include "glm/ext/matrix_float4x4.hpp"
#include "util_macros.h"
namespace effect {

class Camera {
  public:
    GETTER(projection);
    GETTER(view);

    Camera(glm::mat4x4 projection, glm::mat4x4 view, float aspect_ratio)
        : m_projection{projection}, m_view{view},
          m_aspect_ratio{aspect_ratio} {};

  private:
    glm::mat4x4 m_projection{};
    glm::mat4x4 m_view{};
    float m_aspect_ratio{};
};

} // namespace effect

#endif
