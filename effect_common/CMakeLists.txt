file(GLOB SRC_LIB CONFIGURE_DEPENDS 
  src/*.cpp
  src/*/*.cpp
  src/*/*/*.cpp
)

add_library(EffectCommon STATIC ${SRC_LIB})

set_target_properties(EffectCommon PROPERTIES CXX_STANDARD 26)
set_target_properties(EffectCommon PROPERTIES EXPORT_COMPILE_COMMANDS ON)

target_include_directories(EffectCommon PUBLIC src)
target_include_directories(EffectCommon PUBLIC include)
target_link_libraries(EffectCommon PUBLIC ${PUBLIC_LIBS} PRIVATE Vulkan::Vulkan)

if (NOT CMAKE_BUILD_TYPE STREQUAL Release)
  target_compile_options(EffectCommon PRIVATE -Wall -Wextra -Werror -Wfatal-errors -Wswitch-enum)
  target_link_options(EffectCommon PRIVATE -Wall -Wextra -Werror -Wfatal-errors -Wswitch-enum)
endif()

