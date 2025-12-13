#include "effect/debug/logger.h"
#include "effect/gltf/gltf_loader.h"
#include "effect/primitives/vertex.h"
#include "effect_vulkan/common.h"
#include "effect_vulkan/rendering/mesh.h"
#include "effect_vulkan/scene/scene.h"
#include "effect_vulkan/scene/scene_node.h"
#include "effect_vulkan/transfer/data_writer.h"
#include <expected>
#include <format>
#include <vector>

using namespace effect::api::vulkan;

std::expected<NodeID, std::string>
Scene::node_from_gltf(const Device& device, DataWriter& writer,
                      const GLTFLoader& loader, const Queue& queue,
                      uint32_t node_index) {
    // When loading a singular node, only load the data the node directly needs,
    // upload the data bottom up.
    // Consider what to do for missing materials etc.
    // Do not assume any of the data already exists in scene, start fresh
}
