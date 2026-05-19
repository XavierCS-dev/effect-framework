#ifndef EFFECT_RENDERER_CAMERA_HPP
#define EFFECT_RENDERER_CAMERA_HPP

#include "effect_common/debug/logger.hpp"
#include "effect_renderer/common.hpp"
#include "glm/ext/matrix_clip_space.hpp"
#include "glm/ext/matrix_float4x4.hpp"
#include "glm/ext/matrix_transform.hpp"
namespace effect::renderer {

struct Camera2DDesc {
    CameraType cam_type;
    uint32_t window_width;
    uint32_t window_height;
    float fovy;
    uint32_t base_width;
    uint32_t base_height;
    uint32_t scale_factor;
};

inline glm::mat4 rebuild_projection(Camera2DDesc desc) {
    float aspect_ratio =
        static_cast<float>(desc.window_width) / desc.window_height;
    switch (desc.cam_type) {
    case CameraType::ePerspective:
        return glm::perspectiveLH(desc.fovy, aspect_ratio, 10000.0f, 0.01f);
    case CameraType::eOrthographic:
        uint32_t resolution_factor =
            std::min(desc.window_width / desc.base_width,
                     desc.window_height / desc.base_height);
        float scale_factor = desc.scale_factor * resolution_factor;
        return glm::orthoLH<float>(
            -static_cast<float>(desc.window_width) / scale_factor,
            static_cast<float>(desc.window_width) / scale_factor,
            -static_cast<float>(desc.window_height) / scale_factor,
            static_cast<float>(desc.window_height) / scale_factor, 1000.0,
            0.01);
    };
    effect::log_err("Invalid camera type selected",
                    std::source_location::current(), false);
    return glm::identity<glm::mat4>();
}

struct Camera2D {
    glm::mat4 projection{};
    glm::mat4 view{};
    CameraType cam_type{};
    float fovy;
    uint32_t base_width;
    uint32_t base_height;
    uint32_t scale_factor;

    void rebuild(uint32_t window_width, uint32_t window_height);
    static Camera2D build(const Camera2DDesc& desc);
};
} // namespace effect::renderer

#endif
