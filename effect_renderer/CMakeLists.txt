file(GLOB SRC_LIB CONFIGURE_DEPENDS 
  src/*.cpp
  src/*/*.cpp
  src/*/*/*.cpp
)

add_library(EffectRenderer STATIC ${SRC_LIB})

set_target_properties(EffectRenderer PROPERTIES CXX_STANDARD 26)
set_target_properties(EffectRenderer PROPERTIES EXPORT_COMPILE_COMMANDS ON)

target_include_directories(EffectRenderer PUBLIC src)
target_include_directories(EffectRenderer PUBLIC include)
target_link_libraries(EffectRenderer PUBLIC ${PUBLIC_LIBS} EffectCommon)


if (NOT CMAKE_BUILD_TYPE STREQUAL Release)
  target_compile_options(EffectRenderer PRIVATE -Wall -Wextra -Werror -Wfatal-errors -Wswitch-enum)
  target_link_options(EffectRenderer PRIVATE -Wall -Wextra -Werror -Wfatal-errors -Wswitch-enum)
endif()

