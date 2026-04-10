cmake_minimum_required(VERSION 3.31..4.1)
project(EffectCommon VERSION 0.0.1 DESCRIPTION "Common tooling for the effect engine and renderer" LANGUAGES C CXX)
set(CXX_STANDARD_REQUIRED ON)
set(CXX_STANDARD 26)
set(CMAKE_CXX_SCAN_FOR_MODULES OFF)
set(CMAKE_CXX_FLAGS_RELEASE "${CMAKE_CXX_FLAGS_RELEASE} -O3")
set(CMAKE_CXX_FLAGS_DEBUG "${CMAKE_CXX_FLAGS_DEBUG} -O1")

find_package(Vulkan REQUIRED)

set(SDL_X11_XTEST OFF)
add_compile_definitions(GLM_FORCE_LEFT_HANDED GLM_FORCE_DEPTH_ZERO_TO_ONE)
set(IMGUI_VER "1.90.9")
set(GLM_VER "1.0.1")
set(FASTGLTF_VER "0.9.0")
set(SDL_VER "3.4.4")

if (NOT TARGET DearImGUI)
  add_subdirectory("${PROJECT_SOURCE_DIR}/deps/imgui-${IMGUI_VER}")
endif()
if (NOT TARGET glm)
  add_subdirectory("${PROJECT_SOURCE_DIR}/deps/glm-${GLM_VER}")
endif()
if (NOT TARGET fastgltf)
  add_subdirectory("${PROJECT_SOURCE_DIR}/deps/fastgltf-${FASTGLTF_VER}" SYSTEM)
endif()
if (NOT TARGET stb)
  add_subdirectory("${PROJECT_SOURCE_DIR}/deps/stb")
endif()
if (NOT TARGET SDL3::SDL3)
  add_subdirectory("${PROJECT_SOURCE_DIR}/deps/SDL3-${SDL_VER}")
endif()


set(PUBLIC_LIBS DearImGUI glm fastgltf stb SDL3::SDL3)

if(NOT CMAKE_BUILD_TYPE STREQUAL Release)
  set(CMAKE_BUILD_TYPE Debug)
  message("EFFECT COMMON: Compiling in debug mode!")
else()
  set(CMAKE_BUILD_TYPE Release)
  add_compile_definitions(NDEBUG)
  message("EFFECT_COMMON: Compiling in release mode!")
  message("EFFECT_COMMON: Set EFFECT_DEBUG_MODE env for debug mode.")
endif()

file(GLOB SRC_LIB CONFIGURE_DEPENDS 
  src/*.cpp
  src/*/*.cpp
  src/*/*/*.cpp
  deps/include/*.cpp
)

add_library(EffectCommon STATIC ${SRC_LIB})

set_target_properties(EffectCommon PROPERTIES CXX_STANDARD 26)
set_target_properties(EffectCommon PROPERTIES EXPORT_COMPILE_COMMANDS ON)

target_include_directories(EffectCommon PUBLIC src)
target_include_directories(EffectCommon PUBLIC include)
target_link_libraries(EffectCommon PUBLIC ${PUBLIC_LIBS} PRIVATE Vulkan::Vulkan)


if (DEFINED ENV{EFFECT_DEBUG_MODE})
  target_compile_options(EffectCommon PRIVATE -Wall -Wextra -Werror -Wfatal-errors -Wswitch-enum)
  target_link_options(EffectCommon PRIVATE -Wall -Wextra -Werror -Wfatal-errors -Wswitch-enum)
  if (DEFINED ENV{EFFECT_DEBUG_ASAN})
    set (CMAKE_CXX_FLAGS_DEBUG "${CMAKE_CXX_FLAGS_DEBUG} -g -fno-omit-frame-pointer -fsanitize=address")
    set (CMAKE_LINKER_FLAGS_DEBUG "${CMAKE_LINKER_FLAGS_DEBUG} -g -fno-omit-frame-pointer -fsanitize=address")
  endif()
endif()

