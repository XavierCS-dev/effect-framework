cmake_minimum_required(VERSION 3.31..4.1)
project(EffectEngine VERSION 0.0.1 DESCRIPTION "The Effect game engine" LANGUAGES C CXX)
set(CXX_STANDARD_REQUIRED ON)
set(CXX_STANDARD 26)
set(C_STANDARD 23)
set(CMAKE_CXX_SCAN_FOR_MODULES OFF)
set(CMAKE_CXX_FLAGS_RELEASE "${CMAKE_CXX_FLAGS_RELEASE} -O3")
set(CMAKE_CXX_FLAGS_DEBUG "${CMAKE_CXX_FLAGS_DEBUG} -O1")


add_subdirectory("deps/SDL")
add_subdirectory("../effect_renderer" "${CMAKE_BINARY_DIR}/effect_renderer")


set(LIBS SDL3::SDL3 EffectRendererLib)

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

add_executable(EffectEngine ${SRC})
set_target_properties(EffectEngine PROPERTIES CXX_STANDARD 26)
set_target_properties(EffectEngine PROPERTIES EXPORT_COMPILE_COMMANDS ON)
target_include_directories(EffectEngine PUBLIC include PRIVATE src)
target_link_libraries(EffectEngine PRIVATE EffectEngineLib ${LIBS})


if (DEFINED ENV{EFFECT_DEBUG_MODE})
  target_compile_options(EffectEngineLib PRIVATE -Wall -Wextra -Werror -Wfatal-errors -Wswitch-enum)
  target_link_options(EffectEngineLib PRIVATE -Wall -Wextra -Werror -Wfatal-errors -Wswitch-enum)
  if (DEFINED ENV{EFFECT_DEBUG_ASAN})
    set (CMAKE_CXX_FLAGS_DEBUG "${CMAKE_CXX_FLAGS_DEBUG} -fno-omit-frame-pointer -fsanitize=address")
    set (CMAKE_LINKER_FLAGS_DEBUG "${CMAKE_LINKER_FLAGS_DEBUG} -fno-omit-frame-pointer -fsanitize=address")
  endif()
endif()

