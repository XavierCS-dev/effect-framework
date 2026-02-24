cmake_minimum_required(VERSION 3.31..4.1)
set(CXX_STANDARD_REQUIRED ON)
set(CXX_STANDARD 26)
set(C_STANDARD 23)
set(CMAKE_CXX_SCAN_FOR_MODULES OFF)
set(CMAKE_CXX_FLAGS_RELEASE "${CMAKE_CXX_FLAGS_RELEASE} -O3")
set(CMAKE_CXX_FLAGS_DEBUG "${CMAKE_CXX_FLAGS_DEBUG} -O1")
include(FetchContent)
add_compile_definitions(GLM_FORCE_LEFT_HANDED GLM_FORCE_DEPTH_ZERO_TO_ONE)

add_subdirectory("deps/SDL")
add_subdirectory("../effect_renderer" "${CMAKE_BINARY_DIR}/effect_renderer")
FetchContent_Declare(EffectCommon SOURCE_DIR "${CMAKE_CURRENT_SOURCE_DIR}/../effect_common")
FetchContent_MakeAvailable(EffectCommon)


set(LIBS SDL3::SDL3 EffectCommon EffectRendererLib)

if(DEFINED ENV{EFFECT_DEBUG_MODE})
  set(CMAKE_BUILD_TYPE Debug)
  message("EFFECT RENDERER: Compiling in debug mode!")
else()
  set(CMAKE_BUILD_TYPE Release)
  add_compile_definitions(NDEBUG)
  message("EFFECT_RENDERER: Compiling in release mode!")
  message("EFFECT RENDERER: Set EFFECT_DEBUG_MODE env for debug mode.")
endif()


file(GLOB SRC CONFIGURE_DEPENDS 
  main.cpp
  src/*.cpp
  src/*/*.cpp
  src/*/*/*.cpp
  deps/include/*.cpp
)


file(GLOB SRC_LIB CONFIGURE_DEPENDS 
  src/*.cpp
  src/*/*.cpp
  src/*/*/*.cpp
  deps/include/*.cpp
)


add_library(EffectEngineLib STATIC ${SRC_LIB})
set_target_properties(EffectEngineLib PROPERTIES CXX_STANDARD 26)
set_target_properties(EffectEngineLib PROPERTIES EXPORT_COMPILE_COMMANDS ON)
target_include_directories(EffectEngineLib PUBLIC include PRIVATE src)
target_link_libraries(EffectEngineLib PRIVATE ${LIBS})


if (DEFINED ENV{EFFECT_DEBUG_MODE})
  target_compile_options(EffectEngineLib PRIVATE -Wall -Wextra -Werror -Wfatal-errors -Wswitch-enum)
  target_link_options(EffectEngineLib PRIVATE -Wall -Wextra -Werror -Wfatal-errors -Wswitch-enum)
  if (DEFINED ENV{EFFECT_DEBUG_ASAN})
    set (CMAKE_CXX_FLAGS_DEBUG "${CMAKE_CXX_FLAGS_DEBUG} -g -fno-omit-frame-pointer -fsanitize=address")
    set (CMAKE_LINKER_FLAGS_DEBUG "${CMAKE_LINKER_FLAGS_DEBUG} -g -fno-omit-frame-pointer -fsanitize=address")
  endif()
endif()

