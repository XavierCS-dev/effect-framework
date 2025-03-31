#ifndef EFFECT_MESH_BUFFERS_H
#define EFFECT_MESH_BUFFERS_H

#include "buffer.h"
#include <vulkan/vulkan.hpp>
namespace effect {
struct Mesh {
    Buffer vertex_buffer;
    Buffer index_buffer;
    vk::DeviceAddress vertex_buffer_address;
};
} // namespace effect

#endif
