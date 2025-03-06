#include "pipeline_descriptors.h"
#include "util.h"
#include <cstdint>
#include <fstream>
#include <print>
#include <vulkan/vulkan_enums.hpp>
#include <vulkan/vulkan_handles.hpp>
#include <vulkan/vulkan_structs.hpp>

using namespace effect;

vk::PipelineLayout PipelineLayoutBuilder::build(vk::Device device) {
    auto info = vk::PipelineLayoutCreateInfo{}
                    .setFlags(this->flags)
                    .setSetLayouts(this->layouts)
                    .setPushConstantRanges(this->push_constant_ranges);
    try {
        auto layout = device.createPipelineLayout(info);
        return layout;
    } catch (...) {
        std::println(
            "PipelineLayoutBuilder::build(): Pipelinelayout creation failed");
        abort();
    }
}

vk::ShaderModule ShaderModuleBuilder::build(vk::Device device) {
    std::ifstream file{this->code_path, std::ios::binary | std::ios::ate};
    if (!file.is_open()) {
        std::println("Failed to locate shader file: {}", this->code_path);
        abort();
    }
    auto size = file.tellg();
    file.seekg(0, std::ios::beg);
    std::vector<uint32_t> code{};
    code.reserve(size / sizeof(uint32_t));
    code.resize(size / sizeof(uint32_t));
    if (!file.read(reinterpret_cast<char*>(code.data()), size)) {
        std::println("Failed to read shader file: {}", this->code_path);
        abort();
    }
    auto info = vk::ShaderModuleCreateInfo{}
                    .setCode(code)
                    .setCodeSize(size)
                    .setFlags(this->flags)
                    .setPNext(this->next);
    return device.createShaderModule(info);
}
