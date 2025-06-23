#include "effect_vulkan/pipeline/shader_builder.h"
#include <fstream>
#include <ios>
#include <print>

using namespace effect::api::vulkan;

vk::ShaderModule ShaderBuilder::build(vk::Device device) {
    std::ifstream file{desc.shader_path, std::ios::binary | std::ios::ate};
    if (!file.is_open()) {
        std::println("Failed to locate shader file: {}", desc.shader_path);
        abort();
    }
    auto size = file.tellg();
    file.seekg(0, std::ios::beg);
    std::vector<uint32_t> code{};
    code.reserve(size / sizeof(uint32_t));
    code.resize(size / sizeof(uint32_t));
    if (!file.read(reinterpret_cast<char*>(code.data()), size)) {
        std::println("Failed to read shader file: {}", desc.shader_path);
        abort();
    }
    auto info = vk::ShaderModuleCreateInfo{}.setCode(code).setCodeSize(size);
    return device.createShaderModule(info);
}
