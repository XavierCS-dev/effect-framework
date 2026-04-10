cmake_minimum_required(VERSION 3.31..4.1)
project(EffectRenderer VERSION 0.0.1 DESCRIPTION "Renderer created for the Effect Engine" LANGUAGES C CXX)
set(CXX_STANDARD_REQUIRED ON)
set(CXX_STANDARD 26)
set(CMAKE_CXX_SCAN_FOR_MODULES OFF)
set(CMAKE_CXX_FLAGS_RELEASE "${CMAKE_CXX_FLAGS_RELEASE} -O3")
set(CMAKE_CXX_FLAGS_DEBUG "${CMAKE_CXX_FLAGS_DEBUG} -O1")
include(FetchContent)
find_package(Vulkan REQUIRED)

add_compile_definitions(GLM_FORCE_LEFT_HANDED GLM_FORCE_DEPTH_ZERO_TO_ONE)
set(VKBOOTSTRAP_VER "1.4.327")
set(VMA_VER "3.3.0")

if (NOT TARGET vk-bootstrap)
  add_subdirectory("${PROJECT_SOURCE_DIR}/deps/vk-bootstrap-${VKBOOTSTRAP_VER}")
endif()
if (NOT TARGET VmaLib)
  add_subdirectory("${PROJECT_SOURCE_DIR}/deps/include")
endif()

set(PUBLIC_LIBS EffectCommon Vulkan::Vulkan vk-bootstrap VmaLib)

if(NOT CMAKE_BUILD_TYPE STREQUAL Release)
  set(CMAKE_BUILD_TYPE Debug)
  message("EFFECT RENDERER: Compiling in debug mode!")
else()
  set(CMAKE_BUILD_TYPE Release)
  add_compile_definitions(NDEBUG)
  message("EFFECT_RENDERER: Compiling in release mode!")
  message("EFFECT RENDERER: Set EFFECT_DEBUG_MODE env for debug mode.")
endif()

file(GLOB SRC_LIB CONFIGURE_DEPENDS 
  src/*.cpp
  src/*/*.cpp
  src/*/*/*.cpp
  deps/include/*.cpp
)

add_library(EffectRendererLib STATIC ${SRC_LIB})

set_target_properties(EffectRendererLib PROPERTIES CXX_STANDARD 26)
set_target_properties(EffectRendererLib PROPERTIES EXPORT_COMPILE_COMMANDS ON)

target_include_directories(EffectRendererLib PUBLIC src)
target_include_directories(EffectRendererLib PUBLIC include)
target_link_libraries(EffectRendererLib PUBLIC ${PUBLIC_LIBS})


set_source_files_properties(
    "deps/VulkanMemoryAllocator-${VMA_VER}/include/vk_mem_alloc.h"
    PROPERTIES APPEND_STRING PROPERTY COMPILE_FLAGS "-w"
)

if (DEFINED ENV{EFFECT_DEBUG_MODE})
  target_compile_options(EffectRendererLib PRIVATE -Wall -Wextra -Werror -Wfatal-errors -Wswitch-enum)
  target_link_options(EffectRendererLib PRIVATE -Wall -Wextra -Werror -Wfatal-errors -Wswitch-enum)
  if (DEFINED ENV{EFFECT_DEBUG_ASAN})
    set (CMAKE_CXX_FLAGS_DEBUG "${CMAKE_CXX_FLAGS_DEBUG} -g -fno-omit-frame-pointer -fsanitize=address")
    set (CMAKE_LINKER_FLAGS_DEBUG "${CMAKE_LINKER_FLAGS_DEBUG} -g -fno-omit-frame-pointer -fsanitize=address")
  endif()
endif()

