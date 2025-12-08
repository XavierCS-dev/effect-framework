#include "SDL3/SDL_events.h"
#include "SDL3/SDL_init.h"
#include "SDL3/SDL_video.h"
#include "SDL3/SDL_vulkan.h"
#include "effect/debug/logger.h"
#include "effect/gltf/gltf_loader.h"
#include "effect/image/image_data.h"
#include "effect_vulkan/scene/scene_node.h"
#include "fastgltf/core.hpp"
#include "fastgltf/glm_element_traits.hpp"
#include "fastgltf/math.hpp"
#include "fastgltf/tools.hpp"
#include "fastgltf/types.hpp"
#include "fastgltf/util.hpp"
#include "glm/ext/matrix_float4x4.hpp"
#include "glm/ext/vector_float2.hpp"
#include "glm/ext/vector_float3.hpp"
#include "glm/ext/vector_float4.hpp"
#include "glm/gtc/type_ptr.hpp"
#include "stb_image.h"
#include <iostream>
#include <ostream>
#define STB_IMAGE_WRITE_IMPLEMENTATION
#include "stb_image_write.h"

#include "effect_vulkan/instance/instance.h"
#include "effect_vulkan/instance/instance_builder.h"
#include "effect_vulkan/renderer/renderer_builder.h"
#include <format>
#include <print>
#include <variant>
#include <vector>

int main(void) {

    [[maybe_unused]]
    auto loader = effect::GLTFLoader{"test_assets/cube.glb"};

    for (auto& mesh : loader.meshes) {
        for (auto& primtive : mesh.primitives) {
            for (auto& vertex : primtive.vertices) {
                std::println("POSITION: x: {}: y: {}, z: {}", vertex.position.x,
                             vertex.position.y, vertex.position.z);
                std::println("NORMAL: x: {}: y: {}, z: {}", vertex.normal.x,
                             vertex.normal.y, vertex.normal.z);
                std::println("UV: uvx: {} uvy: {}", vertex.uv.x, vertex.uv.y);
            }
            std::println("MATERIAL: {}",
                         primtive.material_index.value_or(9999999));
            std::print("INDICES: ");
            for (auto& index : primtive.indices) {
                std::print("{}", index);
            }
            std::println();
            auto material_index = primtive.material_index.value();
            auto material = loader.materials[material_index];
            auto texture_index = material.texture_index.value();
            auto texture = loader.textures[texture_index];
            auto image_index = texture.image_index.value();
            auto image = loader.images[image_index];
            auto file_name =
                std::format("{}.png", primtive.material_index.value());
            stbi_write_png(file_name.c_str(), image.width, image.height,
                           image.channels, image.data,
                           image.width * image.channels);
        }
    }

    auto grass_top = effect::ImageData{};
    grass_top.data = stbi_load("test_assets/grass_top.png", &grass_top.width,
                               &grass_top.height, &grass_top.channels, 0);
    grass_top.channel_byte_size = 1;
    auto grass_side = effect::ImageData{};
    grass_side.data = stbi_load("test_assets/grass_side.png", &grass_side.width,
                                &grass_side.height, &grass_side.channels, 0);
    grass_side.channel_byte_size = 1;
    auto grass_bottom = effect::ImageData{};
    grass_bottom.data =
        stbi_load("test_assets/grass_base.png", &grass_bottom.width,
                  &grass_bottom.height, &grass_bottom.channels, 0);
    grass_bottom.channel_byte_size = 1;

    auto instance = effect::api::vulkan::InstanceBuilder{}
                        .set_app_name("My Renderer")
                        .set_debug_enable(false)
#ifndef NDEBUG
                        .set_debug_enable(true)
#endif
                        .build();
    SDL_Init(SDL_INIT_VIDEO);
    auto window = SDL_CreateWindow("Memes", 2560, 1440, SDL_WINDOW_VULKAN);
    vk::SurfaceKHR surface;
    SDL_Vulkan_CreateSurface(window, instance.instance(), nullptr,
                             reinterpret_cast<VkSurfaceKHR*>(&surface));

    // C wrapper API will have custom present mode, extent etc types
    auto renderer = effect::api::vulkan::RendererBuilder()
                        .set_window_dimensions({2560, 1440})
                        .set_present_mode(vk::PresentModeKHR::eFifo)
                        .set_surface(surface)
                        .build(std::move(instance));

    // TODO: pass pointer to image data here, incl length, dimensions etc
    renderer.init_data(grass_top, grass_side, grass_bottom);

    auto running = true;

    while (running) {
        SDL_Event event;
        while (SDL_PollEvent(&event)) {
            switch (event.type) {
            case SDL_EVENT_QUIT:
                running = false;
                break;
            case SDL_EVENT_WINDOW_RESIZED:
                int width;
                int height;
                SDL_GetWindowSizeInPixels(window, &width, &height);
                renderer.resize(width, height);
                break;
            default:
                break;
            }
        }
        renderer.draw();
    }

    renderer.idle();
    auto [ninstance, nsurface] = renderer.destroy();
    SDL_Vulkan_DestroySurface(ninstance.instance(), nsurface, nullptr);
    ninstance.destroy();
    SDL_DestroyWindow(window);
    SDL_Quit();
    stbi_image_free(grass_top.data);
    stbi_image_free(grass_side.data);
    stbi_image_free(grass_bottom.data);
}
