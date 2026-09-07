#ifndef EFFECT_RENDERER_CAMERA_HPP
#define EFFECT_RENDERER_CAMERA_HPP

#include "glm/ext/matrix_float4x4.hpp"
#include <cstddef>
#include <span>
#include <vector>
namespace effect::game {

enum class ProjectionType {
    ePerspective,
};

struct Camera3DDesc {
    /// Width in pixels
    float width{};
    /// height in pixels
    float height{};
    /// Y FOV in radians
    float fovy{};
    /// Near plane distance
    float near{};
    /// Far plane distance
    float far{};
    ProjectionType projection_type{};
};

struct CameraMatrices {
    glm::mat4 projection{};
    glm::mat4 view{};
};

class Camera3D {
  public:
    float fovy() { return m_fovy; }
    ProjectionType projection_type() { return m_projection_type; }

    Camera3D(CameraMatrices matrices, float width, float height, float fovy,
             float near, float far, ProjectionType projection_type)
        : m_matrices{matrices}, m_width{width}, m_height{height}, m_fovy{fovy},
          m_near{near}, m_far{far}, m_projection_type{projection_type} {}

    static Camera3D build(const Camera3DDesc& desc);

    static glm::mat4 build_projection(float width, float height, float fovy,
                                      float near, float far,
                                      ProjectionType projection_type);
    void update_projection();

    void set_dimensions(float width, float height);
    void set_fov(float fovy);

    static consteval size_t data_size() { return sizeof(CameraMatrices); }
    std::span<const std::byte> data_ref() const;
    std::array<std::byte, sizeof(CameraMatrices)> data() const;

  private:
    CameraMatrices m_matrices{};
    float m_width{};
    float m_height{};
    float m_fovy{};
    float m_near{};
    float m_far{};
    ProjectionType m_projection_type{};
};
} // namespace effect::game

#endif
