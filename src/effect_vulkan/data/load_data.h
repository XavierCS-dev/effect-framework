#ifndef EFFECT_VULKAN_LOAD_DATA_H
#define EFFECT_VULKAN_LOAD_DATA_H

#include "effect/gltf/gltf_loader.h"
#include "effect/primitives/render_node.h"
#include "effect_vulkan/device/device.h"
#include "effect_vulkan/scene/scene_data.h"
#include "effect_vulkan/transfer/data_writer.h"
#include <cstddef>
namespace effect::api::vulkan {

// Loader can't be const because compiler rejects conversion of const indices
// vector to a const span
RenderNode load_gltf_node(const Device& device, const Queue& queue,
                          DataWriter& writer, GLTFAssetLoader& loader,
                          SceneData& data, size_t node_idx);
} // namespace effect::api::vulkan

#endif
