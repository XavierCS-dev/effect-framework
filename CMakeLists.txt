cmake_minimum_required(VERSION 3.31..4.1)
project(EffectRenderer VERSION 0.0.1 DESCRIPTION "Renderer created for the Effect Engine" LANGUAGES C CXX)
set(CXX_STANDARD_REQUIRED ON)
set(CXX_STANDARD 26)
set(CMAKE_CXX_SCAN_FOR_MODULES OFF)
set(CMAKE_CXX_FLAGS_RELEASE "${CMAKE_CXX_FLAGS_RELEASE} -O3")
set(CMAKE_CXX_FLAGS_DEBUG "${CMAKE_CXX_FLAGS_DEBUG} -O1")


if(DEFINED ENV{EFFECT_DEBUG_MODE})
  set(CMAKE_BUILD_TYPE Debug)
  message("EFFECT RENDERER: Compiling in debug mode!")
else()
  set(CMAKE_BUILD_TYPE Release)
  add_compile_definitions(NDEBUG)
  message("EFFECT_RENDERER: Compiling in release mode!")
  message("EFFECT RENDERER: Set EFFECT_DEBUG_MODE env for debug mode.")
endif()


find_package(Vulkan REQUIRED)

add_compile_definitions(GLM_FORCE_LEFT_HANDED GLM_FORCE_DEPTH_ZERO_TO_ONE)
set(IMGUI_VER "1.90.9")
set(GLM_VER "1.0.1")
set(VMA_VER "3.3.0")
set(VKBOOTSTRAP_VER "1.4.327")
set(FASTGLTF_VER "0.9.0")
add_subdirectory("deps/imgui-${IMGUI_VER}")
add_subdirectory("deps/glm-${GLM_VER}")
add_subdirectory("deps/vk-bootstrap-${VKBOOTSTRAP_VER}")
add_subdirectory("deps/SDL")
add_subdirectory("deps/fastgltf-${FASTGLTF_VER}" SYSTEM)
add_subdirectory("deps/stb")
add_subdirectory("deps/include")

set(PRIVATE_LIBS vk-bootstrap VmaLib)
set(PUBLIC_LIBS DearImGUI glm Vulkan::Vulkan SDL3::SDL3 fastgltf stb)


# Will need to sort out a for loop or recursive macro at some point for this and target_include_directories
file(GLOB SRC CONFIGURE_DEPENDS 
  main.cpp
  deps/include/*.cpp
)

file(GLOB SRC_LIB CONFIGURE_DEPENDS 
  src/*.cpp
  src/*/*.cpp
  src/*/*/*.cpp
  deps/include/*.cpp
)

add_executable(EffectRenderer ${SRC})
add_library(EffectRendererLib STATIC ${SRC_LIB})


set_target_properties(EffectRenderer PROPERTIES CXX_STANDARD 26)
set_target_properties(EffectRenderer PROPERTIES EXPORT_COMPILE_COMMANDS ON)
set_target_properties(EffectRendererLib PROPERTIES CXX_STANDARD 26)
set_target_properties(EffectRendererLib PROPERTIES EXPORT_COMPILE_COMMANDS ON)

target_include_directories(EffectRendererLib PRIVATE src)
target_include_directories(EffectRendererLib PUBLIC include)
target_link_libraries(EffectRendererLib PRIVATE ${PRIVATE_LIBS} PUBLIC ${PUBLIC_LIBS})

target_link_libraries(EffectRenderer PUBLIC ${PUBLIC_LIBS} EffectRendererLib)

target_include_directories(EffectRenderer PUBLIC STATIC include)


set_source_files_properties(
    "deps/VulkanMemoryAllocator-3.3.0/include/vk_mem_alloc.h"
    PROPERTIES APPEND_STRING PROPERTY COMPILE_FLAGS "-w"
)

if (DEFINED ENV{EFFECT_DEBUG_MODE})
  target_compile_options(EffectRendererLib PRIVATE -Wall -Wextra -Werror -Wfatal-errors -Wswitch-enum)
  target_link_options(EffectRendererLib PRIVATE -Wall -Wextra -Werror -Wfatal-errors -Wswitch-enum)
  if (DEFINED ENV{EFFECT_DEBUG_ASAN})
    set (CMAKE_CXX_FLAGS_DEBUG "${CMAKE_CXX_FLAGS_DEBUG} -fno-omit-frame-pointer -fsanitize=address")
    set (CMAKE_LINKER_FLAGS_DEBUG "${CMAKE_LINKER_FLAGS_DEBUG} -fno-omit-frame-pointer -fsanitize=address")
  endif()
endif()


