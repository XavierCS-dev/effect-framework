cmake_minimum_required(VERSION 3.31...4.1)
project(EffectFramework VERSION 0.0.3 DESCRIPTION "The Effect game framework" LANGUAGES C CXX)
set(CXX_STANDARD_REQUIRED ON)
set(CXX_STANDARD 26)
set(C_STANDARD 23)
set(CMAKE_CXX_SCAN_FOR_MODULES OFF)
set(CMAKE_CXX_FLAGS_RELEASE "${CMAKE_CXX_FLAGS_RELEASE} -O3")
set(CMAKE_CXX_FLAGS_DEBUG "${CMAKE_CXX_FLAGS_DEBUG} -O1 -pedantic")
include(FetchContent)

add_subdirectory("effect_renderer")
add_subdirectory("effect_common")

add_compile_definitions(GLM_FORCE_DEPTH_ZERO_TO_ONE)

if(NOT CMAKE_BUILD_TYPE STREQUAL Release)
  set(CMAKE_BUILD_TYPE Debug)
  message("EFFECT ENGINE: Compiling in debug mode!")
else()
  add_compile_definitions(NDEBUG)
  message("EFFECT_ENGINE: Compiling in release mode!")
  message("EFFECT_ENGINE: Set EFFECT_DEBUG_MODE env for debug mode.")
endif()



# TODO: Everything beyond this point
set(LIBS EffectRendererLib EffectCommon)

add_library(EffectFramework STATIC main.cpp)

set_target_properties(EffectFramework PROPERTIES CXX_STANDARD 26)
set_target_properties(EffectFramework PROPERTIES EXPORT_COMPILE_COMMANDS ON)
target_link_libraries(EffectFramework PUBLIC ${LIBS})
