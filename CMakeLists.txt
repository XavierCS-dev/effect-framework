cmake_minimum_required(VERSION 3.28)
project(EffectRenderer VERSION 0.0.1)
set(CXX_STANDARD_REQUIRED ON)
set(CXX_STANDARD 23)

file(GLOB SRC
  main.cpp
  src/*.cpp
  headers/*.h
)

add_executable(EffectRenderer ${SRC})
find_package(Vulkan REQUIRED)

set(LIBS
DearImGUI
glm
vk-bootstrap
Vulkan::Vulkan
SDL3::SDL3
)

add_subdirectory("deps/imgui-1.90.9")
add_subdirectory("deps/glm-1.0.1")
add_subdirectory("deps/VulkanMemoryAllocator-3.1.0")
add_subdirectory("deps/vk-bootstrap-1.3.289")
add_subdirectory("deps/SDL")

set_target_properties(EffectRenderer PROPERTIES CXX_STANDARD 23)
set_target_properties(EffectRenderer PROPERTIES EXPORT_COMPILE_COMMANDS ON)

target_link_libraries(EffectRenderer PUBLIC ${LIBS})
target_include_directories(EffectRenderer PUBLIC 
                           "${PROJECT_SOURCE_DIR}/headers" 
                           "${PROJECT_SOURCE_DIR}/src"
                           "${PROJECT_SOURCE_DIR}/deps/stb"
                           "${PROJECT_SOURCE_DIR}/deps/VulkanMemoryAllocator-3.1.0/include"
)
