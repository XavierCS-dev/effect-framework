#include "mesh_loader.h"
#include "buffers.h"
#include "effect_debug.h"
#include "immediate_submit.h"
#include "mesh.h"
#include "submission.h"
#include <print>

using namespace effect;

EffectError MeshLoader::upload_mesh(const Mesh &mesh, VulkanHandles &handles,
                                    ImmediateSubmit &immediate_submit) {
    auto vbuf_size = mesh.get_vertex_buffer_size();
    auto ibuf_size = mesh.get_index_buffer_size();
    auto staging_buffer = AllocatedBufferBuilder{}
                              .set_allocation_size(vbuf_size + ibuf_size)
                              .set_allocator(handles.allocator)
                              .set_memory_usage(VMA_MEMORY_USAGE_CPU_ONLY)
                              .set_usage(vk::BufferUsageFlagBits::eTransferSrc)
                              .build();
    void *data = staging_buffer.allocation_info.pMappedData;
    std::memcpy(data, mesh.get_vertex_data(), vbuf_size);

    std::memcpy((char *)data + mesh.get_vertex_buffer_size(),
                mesh.get_index_data(), mesh.get_index_buffer_size());

    if (vbuf_size != mesh_buffers.vertex_buffer_size) {
        std::println("Vertex Buffer size mismatch");
        std::abort();
    }
    if (ibuf_size != mesh_buffers.index_buffer_size) {
        std::println("Index Buffer size mismatch");
        std::abort();
    }

    immediate_submit_cmd(
        [&](vk::CommandBuffer cmd) {
            auto vertex_copy =
                vk::BufferCopy{0}.setDstOffset(0).setSrcOffset(0).setSize(
                    vbuf_size);
            cmd.copyBuffer(staging_buffer.buffer,
                           mesh_buffers.vertex_buffer.buffer, 1, &vertex_copy);
            auto index_copy = vk::BufferCopy{0}
                                  .setDstOffset(0)
                                  .setSrcOffset(vbuf_size)
                                  .setSize(ibuf_size);
            cmd.copyBuffer(staging_buffer.buffer,
                           mesh_buffers.index_buffer.buffer, 1, &index_copy);
        },
        handles, immediate_submit);

    staging_buffer.destroy(); // perhaps implement deconstructor then move
    // semantics later on...
}
