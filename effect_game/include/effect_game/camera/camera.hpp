#ifndef EFFECT_RENDERER_CAMERA_HPP
#define EFFECT_RENDERER_CAMERA_HPP

#include "glm/detail/qualifier.hpp"
#include "glm/ext/matrix_float4x4.hpp"
#include "glm/ext/vector_float3.hpp"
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
    ProjectionType projection_type{};
    float move_speed{};
    float look_speed{};
};

struct CameraMatrices {
    glm::mat4 projection{};
    glm::mat4 view{};
};

class Camera3D {
  public:
    float fovy() const { return m_fovy; }
    ProjectionType projection_type() const { return m_projection_type; }
    glm::vec3 position() const { return m_position; }

    Camera3D(CameraMatrices matrices, float width, float height, float fovy,
             ProjectionType projection_type, float move_speed, float look_speed)
        : m_matrices{matrices}, m_width{width}, m_height{height}, m_fovy{fovy},
          m_projection_type{projection_type}, m_move_speed{move_speed},
          m_look_speed{look_speed} {}

    Camera3D(const Camera3D& camera) = delete;
    Camera3D(Camera3D&&) = default;
    Camera3D& operator=(const Camera3D&&) = delete;
    Camera3D& operator=(Camera3D&&) = default;
    ~Camera3D() = default;

    static Camera3D build(const Camera3DDesc& desc);

    static glm::mat4 build_projection(float width, float height, float fovy,
                                      ProjectionType projection_type);
    static glm::mat4 build_view(glm::vec3 position, glm::vec3 front,
                                glm::vec3 up);
    void update_projection();
    void update_view();

    void set_dimensions(float width, float height);
    void set_fov(float fovy);
    void set_translation(glm::vec3 position);
    void translate(glm::vec3 velocity);
    void set_position(glm::vec3 position);
    void set_move_speed(float move_speed);
    void set_look_speed(float look_speed);
    void set_rotation(float yaw, float pitch);
    void rotate(float x_movement, float y_movement);

    static consteval size_t data_size() { return sizeof(CameraMatrices); }
    std::span<const std::byte> data_ref() const;
    std::array<std::byte, sizeof(CameraMatrices)> data() const;

  private:
    CameraMatrices m_matrices{};
    float m_width{};
    float m_height{};
    float m_fovy{};
    ProjectionType m_projection_type{};
    float m_move_speed{1.0};
    float m_look_speed{0.1};
    constexpr static float m_near{0.01};
    constexpr static float m_far{1000.0};
    glm::vec3 m_position{0.0, 0.0, 0.0};
    glm::vec3 m_front{0.0, 0.0, 1.0};
    glm::vec3 m_up{0.0, 1.0, 0.0};
    float m_yaw{90.0};
    float m_pitch{};
};
} // namespace effect::game

#endif
