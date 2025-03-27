add_library(VmaLib)


target_sources(VmaLib PRIVATE
  vma/vma_implementation.cpp
  vma/include/vma.h
)

add_subdirectory(${PROJECT_SOURCE_DIR}/deps/VulkanMemoryAllocator-${VMA_VER} ${PROJECT_SOURCE_DIR}/build/vma)

target_include_directories(VmaLib PUBLIC vma/include)

target_link_libraries(VmaLib PUBLIC GPUOpen::VulkanMemoryAllocator)

target_compile_options(VmaLib PRIVATE -w)
