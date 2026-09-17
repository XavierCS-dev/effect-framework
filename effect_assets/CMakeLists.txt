file(GLOB SRC_LIB CONFIGURE_DEPENDS 
  src/*.cpp
  src/*/*.cpp
  src/*/*/*.cpp
)

add_library(EffectAssets STATIC ${SRC_LIB})

set_target_properties(EffectAssets PROPERTIES CXX_STANDARD 26)
set_target_properties(EffectAssets PROPERTIES EXPORT_COMPILE_COMMANDS ON)

target_include_directories(EffectAssets PUBLIC src)
target_include_directories(EffectAssets PUBLIC include)
target_link_libraries(EffectAssets PUBLIC ${PUBLIC_LIBS} PRIVATE Vulkan::Vulkan EffectCommon)

if (NOT CMAKE_BUILD_TYPE STREQUAL Release)
  target_compile_options(EffectAssets PRIVATE -Wall -Wextra -Werror -Wfatal-errors -Wswitch-enum -O1 -g)
endif()

