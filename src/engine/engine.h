#ifndef EFFECT_ENGINE_H
#define EFFECT_ENGINE_H

#include "SDL3/SDL_video.h"
#include "descriptors.h"
#include "frame_data.h"
#include "images.h"
#include "imgui_handler.h"
#include "immediate_submit.h"
#include "mesh.h"
#include "mesh_loader.h"
#include "pipeline.h"
#include "scene_data.h"
#include "screen.h"
#include "vertex.h"
#include "vk_mem_alloc.h"
#include "vulkan_handles.h"
#include <functional>
#include <memory>
#include <vulkan/vulkan_handles.hpp>
#include <vulkan/vulkan_structs.hpp>

namespace effect {

class EffectRenderer {
    // TODO:
    // figure out all Vulkan components needed..
    // Redesign vulkan handles structure.
    // Descriptor Allocator --> Image ---> Screen
    // Check Image Loader structure, may need redesign.
    // Redesign screen structure. Option to create an SDL screen
    // or accept a handle to an SDL screen, set requirements on this, eg must be
    // SDL3.
    // Redesign buffer creation and management Redesign pipeline structure
    // and its creation. Update the command submission class to work with
    // multiple threads and somehow function withing a ring buffer Design new
    // Effect Renderer class and Renderer builder with the goal of being a
    // renderer.
};

} // namespace effect

#endif
