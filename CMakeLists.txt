cmake_minimum_required(VERSION 3.28)
project(EffectRenderer VERSION 0.0.1)
set(CXX_STANDARD_REQUIRED ON)
set(CXX_STANDARD 23)

# Will need to sort out a for loop or recursive macro at some point for this and target_include_directories
file(GLOB SRC
  main.cpp
  src/*.cpp
  src/*/*.cpp
)

file(GLOB SRC_LIB
  main.c
  src/*.cpp
  src/*/*.cpp
)

add_executable(EffectRenderer ${SRC})
add_library(EffectRendererLib STATIC ${SRC_LIB})
find_package(Vulkan REQUIRED)

set(CMAKE_CXX_FLAGS_RELEASE "-O3")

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
)

set(IMGUI_VER "1.90.9")
set(GLM_VER "1.0.1")
set(VMA_VER "3.1.0")
set(VKBOOTSTRAP_VER "1.3.289")
set(FASTGLTF_VER "0.8.0")

add_subdirectory("deps/imgui-${IMGUI_VER}")
add_subdirectory("deps/glm-${GLM_VER}")
add_subdirectory("deps/VulkanMemoryAllocator-${VMA_VER}")
add_subdirectory("deps/vk-bootstrap-${VKBOOTSTRAP_VER}")
add_subdirectory("deps/SDL")
add_subdirectory("deps/fastgltf-${FASTGLTF_VER}")

if(DEFINED ENV{EFFECT_DEBUG_MODE})
  message("EFFECT RENDERER: Compiling in debug mode!")
else()
  message("EFFECT_RENDERER: Compiling in release mode!")
  message("EFFECT RENDERER: Set EFFECT_DEBUG_MODE env for debug mode.")
endif()

set_target_properties(EffectRenderer PROPERTIES CXX_STANDARD 23)
set_target_properties(EffectRenderer PROPERTIES EXPORT_COMPILE_COMMANDS ON)

target_link_libraries(EffectRenderer PUBLIC ${LIBS})

target_include_directories(EffectRenderer PUBLIC 
                           "${PROJECT_SOURCE_DIR}/include"
                           "${PROJECT_SOURCE_DIR}/src/windowing" 
                           "${PROJECT_SOURCE_DIR}/src/core" 
                           "${PROJECT_SOURCE_DIR}/src/scene" 
                           "${PROJECT_SOURCE_DIR}/src/mesh" 
                           "${PROJECT_SOURCE_DIR}/src/util" 
                           "${PROJECT_SOURCE_DIR}/src/gpu" 
                           "${PROJECT_SOURCE_DIR}/src/handles" 
                           "${PROJECT_SOURCE_DIR}/src/gui" 
                           "${PROJECT_SOURCE_DIR}/src/thirdparty" 
                           "${PROJECT_SOURCE_DIR}/src/engine" 
                           "${PROJECT_SOURCE_DIR}/src"
                           "${PROJECT_SOURCE_DIR}/src/*"
                           "${PROJECT_SOURCE_DIR}/deps/stb"
                           "${PROJECT_SOURCE_DIR}/deps/VulkanMemoryAllocator-${VMA_VER}/include"
)

set_target_properties(EffectRendererLib PROPERTIES CXX_STANDARD 23)
set_target_properties(EffectRendererLib PROPERTIES EXPORT_COMPILE_COMMANDS ON)

target_link_libraries(EffectRendererLib PRIVATE ${LIBS})

target_include_directories(EffectRendererLib PUBLIC 
                           "${PROJECT_SOURCE_DIR}/include"
                           "${PROJECT_SOURCE_DIR}/src/windowing" 
                           "${PROJECT_SOURCE_DIR}/src/core" 
                           "${PROJECT_SOURCE_DIR}/src/scene" 
                           "${PROJECT_SOURCE_DIR}/src/mesh" 
                           "${PROJECT_SOURCE_DIR}/src/util" 
                           "${PROJECT_SOURCE_DIR}/src/gpu" 
                           "${PROJECT_SOURCE_DIR}/src/handles" 
                           "${PROJECT_SOURCE_DIR}/src/gui" 
                           "${PROJECT_SOURCE_DIR}/src/thirdparty" 
                           "${PROJECT_SOURCE_DIR}/src/engine" 
                           "${PROJECT_SOURCE_DIR}/src"
                           "${PROJECT_SOURCE_DIR}/src/*"
                           "${PROJECT_SOURCE_DIR}/deps/stb"
                           "${PROJECT_SOURCE_DIR}/deps/VulkanMemoryAllocator-${VMA_VER}/include"
)

