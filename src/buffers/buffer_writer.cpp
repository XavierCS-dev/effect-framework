#include "buffer_writer.h"
#include "allocation_create_info.h"
#include "buffer.h"
#include "buffer_builder.h"
#include "effect_debug.h"
#include "vma.h"
#include "vulkan_handles.h"
#include <print>
#include <vulkan/vulkan.hpp>
#include <vulkan/vulkan_enums.hpp>
#include <vulkan/vulkan_structs.hpp>

using namespace effect;

/*
void BufferWriter::resize_buffer(Buffer& buffer) {
    // Will need to create a new buffer
    // Then copy contents of old buffer over
}
*/
