#ifndef EFFECT_VULKAN_LOAD_DATA_H
#define EFFECT_VULKAN_LOAD_DATA_H

#include "effect_renderer/gltf/gltf_loader.hpp"
#include "effect_renderer/primitives/render_node.hpp"
#include "effect_vulkan/device/device.h"
#include "effect_vulkan/scene/scene_data.h"
#include "effect_vulkan/transfer/data_writer.h"
#include <cstddef>
namespace effect::api::vulkan {

// Loader can't be const because compiler rejects conversion of const indices
// vector to a const span
renderer::RenderNode load_gltf_node(const Device& device, const Queue& queue,
                                    DataWriter& writer,
                                    renderer::GLTFAssetLoader& loader,
                                    SceneData& data, size_t node_idx);
} // namespace effect::api::vulkan

#endif
