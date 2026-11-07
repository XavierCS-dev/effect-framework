cmake_minimum_required(VERSION 3.5...4.3)
project(EffectFramework VERSION 0.0.3 DESCRIPTION "The Effect game framework" LANGUAGES C CXX)
set(CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CXX_STANDARD 26)
set(C_STANDARD 23)
set(CMAKE_CXX_SCAN_FOR_MODULES OFF)
add_compile_definitions(GLM_FORCE_LEFT_HANDED GLM_FORCE_DEPTH_ZERO_TO_ONE)
include(FetchContent)
find_package(Vulkan REQUIRED)

set(SDL_X11_XTEST OFF)
set(VKBOOTSTRAP_VER "1.4.327")
set(VMA_VER "3.3.0")
set(IMGUI_VER "1.93.0")
set(GLM_VER "1.0.1")
set(FASTGLTF_VER "0.9.0")
set(SDL_VER "3.4.4")


if (ENABLE_TRACY STREQUAL True)
  option(TRACY_ENABLE "" ON)
  option(TRACY_ON_DEMAND "" ON)
endif()


add_subdirectory("${PROJECT_SOURCE_DIR}/third_party/vk-bootstrap-${VKBOOTSTRAP_VER}" SYSTEM)
add_subdirectory("${PROJECT_SOURCE_DIR}/third_party/include" SYSTEM)
add_subdirectory("${PROJECT_SOURCE_DIR}/third_party/imgui-${IMGUI_VER}" SYSTEM)
add_subdirectory("${PROJECT_SOURCE_DIR}/third_party/glm-${GLM_VER}" SYSTEN)
add_subdirectory("${PROJECT_SOURCE_DIR}/third_party/fastgltf-${FASTGLTF_VER}" SYSTEM)
add_subdirectory("${PROJECT_SOURCE_DIR}/third_party/stb" SYSTEM)
add_subdirectory("${PROJECT_SOURCE_DIR}/third_party/SDL3-${SDL_VER}" SYSTEM)
add_subdirectory("${PROJECT_SOURCE_DIR}/third_party/tracy" SYSTEM)

set(PUBLIC_LIBS Vulkan::Vulkan vk-bootstrap VmaLib DearImGUI glm fastgltf stb SDL3::SDL3 Tracy::TracyClient)

set_source_files_properties(
    "third_party/VulkanMemoryAllocator-${VMA_VER}/include/vk_mem_alloc.h"
    PROPERTIES APPEND_STRING PROPERTY COMPILE_FLAGS "-w"
)

if (ENABLE_ASAN STREQUAL True)
  add_compile_options(-fsanitize=address -g)
  message("EFFECT_FRAMEWORK: ASAN ENABLED")
endif()

add_subdirectory("effect_common")
add_subdirectory("effect_assets")
add_subdirectory("effect_game")
add_subdirectory("effect_renderer")


set(LIBS EffectRenderer EffectCommon EffectGame EffectAssets)

add_library(EffectFramework STATIC main.cpp)
if (ENABLE_ASAN STREQUAL True)
  target_link_options(EffectFramework INTERFACE -fsanitize=address -g)
endif()

if(NOT CMAKE_BUILD_TYPE STREQUAL Release)
  set(CMAKE_BUILD_TYPE Debug)
  message("EFFECT ENGINE: Compiling in debug mode!")
else()
  add_compile_definitions(NDEBUG)
  message("EFFECT_ENGINE: Compiling in release mode!")
  message("EFFECT_ENGINE: Set EFFECT_DEBUG_MODE env for debug mode.")
endif()


set_target_properties(EffectFramework PROPERTIES CXX_STANDARD 26)
set_target_properties(EffectFramework PROPERTIES EXPORT_COMPILE_COMMANDS ON)
target_link_libraries(EffectFramework PUBLIC ${LIBS})
