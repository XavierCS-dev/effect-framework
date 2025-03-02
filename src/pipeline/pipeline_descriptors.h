#ifndef EFFECT_PIPELINE_DESCRIPTORS_H
#define EFFECT_PIPELINE_DESCRIPTORS_H

#include <vulkan/vulkan.hpp>
#include <vulkan/vulkan_enums.hpp>

namespace effect {

class ShaderModuleBuilder {
  public:
    ShaderModuleBuilder& set_pnext(void* pnext);
    ShaderModuleBuilder& set_flags(vk::ShaderModuleCreateFlags flags);
    ShaderModuleBuilder& set_code_path(std::string path);
    vk::ShaderModule build(vk::Device device);

    void* pnext{};
    vk::ShaderModuleCreateFlags flags{};
    std::string code_path{};
};

} // namespace effect

#endif
