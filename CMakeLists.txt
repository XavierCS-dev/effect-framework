cmake_minimum_required(VERSION 3.28)
project(EffectRenderer VERSION 0.0.1)
set(CXX_STANDARD_REQUIRED ON)
set(CXX_STANDARD 26)

set(CMAKE_CXX_SCAN_FOR_MODULES OFF)

# Will need to sort out a for loop or recursive macro at some point for this and target_include_directories
file(GLOB SRC CONFIGURE_DEPENDS 
  main.cpp
  src/*.cpp
  src/*/*.cpp
  src/*/*/*.cpp
  deps/include/*.cpp
)

file(GLOB SRC_LIB CONFIGURE_DEPENDS 
  main.c
  src/*.cpp
  src/*/*.cpp
  src/*/*/*.cpp
  deps/include/*.cpp
)

add_executable(EffectRenderer ${SRC})
add_library(EffectRendererLib STATIC ${SRC_LIB})

find_package(Vulkan REQUIRED)

set(CMAKE_CXX_FLAGS_RELEASE "-O3")
set(CMAKE_CXX_FLAGS_DEBUG "-O1 -fdiagnostics-all-candidates")

if(DEFINED ENV{EFFECT_DEBUG_MODE})
  set(CMAKE_BUILD_TYPE Debug)
else()
  set(CMAKE_BUILD_TYPE Release)
  add_compile_definitions(NDEBUG)
endif()


set(LIBS
DearImGUI
glm
vk-bootstrap
Vulkan::Vulkan
SDL3::SDL3
fastgltf
VmaLib
stb
)

set(IMGUI_VER "1.90.9")
set(GLM_VER "1.0.1")
set(VMA_VER "3.3.0")
set(VKBOOTSTRAP_VER "1.4.327")
set(FASTGLTF_VER "0.9.0")

add_compile_definitions(GLM_FORCE_LEFT_HANDED GLM_FORCE_DEPTH_ZERO_TO_ONE)

add_subdirectory("deps/imgui-${IMGUI_VER}")
add_subdirectory("deps/glm-${GLM_VER}")
add_subdirectory("deps/vk-bootstrap-${VKBOOTSTRAP_VER}")
add_subdirectory("deps/SDL")
add_subdirectory("deps/fastgltf-${FASTGLTF_VER}" SYSTEM)
add_subdirectory("deps/stb")
add_subdirectory("deps/include")


if(DEFINED ENV{EFFECT_DEBUG_MODE})
  message("EFFECT RENDERER: Compiling in debug mode!")
else()
  message("EFFECT_RENDERER: Compiling in release mode!")
  message("EFFECT RENDERER: Set EFFECT_DEBUG_MODE env for debug mode.")
endif()

set_target_properties(EffectRenderer PROPERTIES CXX_STANDARD 26)
set_target_properties(EffectRenderer PROPERTIES EXPORT_COMPILE_COMMANDS ON)

target_link_libraries(EffectRenderer PUBLIC ${LIBS})

target_include_directories(EffectRenderer PUBLIC
                           "${PROJECT_SOURCE_DIR}/src/"
)

set_target_properties(EffectRendererLib PROPERTIES CXX_STANDARD 26)
set_target_properties(EffectRendererLib PROPERTIES EXPORT_COMPILE_COMMANDS ON)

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

target_link_libraries(EffectRendererLib PRIVATE ${LIBS})

target_include_directories(EffectRendererLib PUBLIC
                           "${PROJECT_SOURCE_DIR}/src/"
)


