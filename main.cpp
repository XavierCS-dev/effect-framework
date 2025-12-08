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

    // TODO: Testing GLTF loading

    auto data_path = std::filesystem::path{"test_assets/cube.glb"};
    auto parser = fastgltf::Parser{};
    auto data_buffer = fastgltf::GltfDataBuffer::FromPath(data_path);
    if (data_buffer.error() != fastgltf::Error::None) {
        if (data_buffer.error() == fastgltf::Error::InvalidPath) {
            std::println("Here!");
        }
        effect::log_err("Failed to load gltf", std::source_location::current(),
                        true);
    }

    auto asset = parser.loadGltf(data_buffer.get(), data_path.parent_path(),
                                 fastgltf::Options::LoadExternalImages |
                                     fastgltf::Options::LoadExternalBuffers);
    if (auto error = asset.error(); error != fastgltf::Error::None) {
        effect::log_err("Failed to parse gltf", std::source_location::current(),
                        true);
    }

    std::vector<glm::vec3> vertices = {};
    std::vector<glm::vec2> uv = {};
    std::vector<effect::ImageData> image_datas{};
    for (auto& node : asset->nodes) {
        auto& mesh = asset->meshes.at(*node.meshIndex);
        for (auto& primitive : mesh.primitives) {
            auto find_vertices = primitive.findAttribute("POSITION");
            auto& accessor = asset->accessors[find_vertices->accessorIndex];
            if (!accessor.bufferViewIndex.has_value()) {
                effect::log_err("Couldn't find vertices",
                                std::source_location::current(), true);
            }
            fastgltf::iterateAccessorWithIndex<glm::vec3>(
                asset.get(), accessor, [&](glm::vec3 pos, uint32_t index) {
                    vertices.push_back(pos);
                });
            uint32_t material_index = primitive.materialIndex.value();
            auto& material = asset->materials.at(material_index);
            auto texture_coord_index =
                material.pbrData.baseColorTexture.value().texCoordIndex;
            std::string coord = std::format("TEXCOORD_{}", texture_coord_index);
            auto find_uv = primitive.findAttribute(coord);
            auto& uv_accessor = asset->accessors[find_uv->accessorIndex];
            fastgltf::iterateAccessorWithIndex<glm::vec2>(
                asset.get(), uv_accessor,
                [&](glm::vec2 coord, uint32_t index) { uv.push_back(coord); });
            auto texture_index =
                material.pbrData.baseColorTexture.value().textureIndex;
            auto& texture = asset->textures.at(texture_index);
            auto& sampler = asset->samplers.at(texture.samplerIndex.value());
            auto& image = asset->images.at(texture.imageIndex.value());
            auto& image_data = image.data;
            std::visit(fastgltf::visitor{
                           [](auto&) {
                               effect::log_err(
                                   "Invalid variant when visit image data",
                                   std::source_location::current(), true);
                           },
                           [&](fastgltf::sources::BufferView& buffer_view) {},
                           [&](fastgltf::sources::Vector& vector) {
                               auto image_data = effect::ImageData{};
                               image_data.channel_byte_size = 1;
                               image_data.data = stbi_load_from_memory(
                                   reinterpret_cast<const unsigned char*>(
                                       vector.bytes.data()),
                                   static_cast<int>(vector.bytes.size()),
                                   &image_data.width, &image_data.height,
                                   &image_data.channels, 4);
                               image_datas.push_back(image_data);
                           },
                           [&](fastgltf::sources::URI& path) {}},
                       image_data);
        }
    }

    auto idx = 0;
    for (auto& vertex : vertices) {
        std::println("x: {}, y: {}, z: {} | uvx: {}, uvy: {}", vertex[0],
                     vertex[1], vertex[2], uv[idx].x, uv[idx].y);
        idx++;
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
