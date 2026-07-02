file(GLOB SRC_LIB CONFIGURE_DEPENDS 
  src/*.cpp
  src/*/*.cpp
  src/*/*/*.cpp
)

add_library(EffectGame STATIC ${SRC_LIB})

set_target_properties(EffectGame PROPERTIES CXX_STANDARD 26)
set_target_properties(EffectGame PROPERTIES EXPORT_COMPILE_COMMANDS ON)

target_include_directories(EffectGame PUBLIC src)
target_include_directories(EffectGame PUBLIC include)
target_link_libraries(EffectGame PUBLIC ${PUBLIC_LIBS})

if (NOT CMAKE_BUILD_TYPE STREQUAL Release)
  target_compile_options(EffectGame PRIVATE -Wall -Wextra -Werror -Wfatal-errors -Wswitch-enum)
  target_link_options(EffectGame PRIVATE -Wall -Wextra -Werror -Wfatal-errors -Wswitch-enum)
endif()


