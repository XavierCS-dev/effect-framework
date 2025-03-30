#include "draw_image.h"
#include "command_pool.h"
#include "image_descriptors.h"
#include "image_writer.h"
#include "vma.h"
#include "vulkan_handles.h"

using namespace effect;

void DrawImage::to_transfer_src(VulkanHandles& handles, CommandPool& pool) {
    auto transition_info =
        ImageTransitionDescriptor{}
            .set_dst_access(vk::AccessFlagBits2::eTransferRead)
            .set_dst_aspect(vk::ImageAspectFlagBits::eColor)
            .set_dst_layout(vk::ImageLayout::eTransferSrcOptimal)
            .set_dst_queue_family(handles.graphics_queue.queue_family)
            .set_dst_stage(vk::PipelineStageFlagBits2::eTransfer)
            .set_src(this->m_image);
    ImageWriter::transition_image(transition_info, handles, pool);
}

void DrawImage::to_render_attachment_out(VulkanHandles& handles,
                                         CommandPool& pool) {
    this->m_image.m_layout = vk::ImageLayout::eUndefined;
    auto transition_info =
        ImageTransitionDescriptor{}
            .set_dst_access(vk::AccessFlagBits2::eColorAttachmentWrite)
            .set_dst_aspect(vk::ImageAspectFlagBits::eColor)
            .set_dst_layout(vk::ImageLayout::eColorAttachmentOptimal)
            .set_dst_queue_family(handles.graphics_queue.queue_family)
            .set_dst_stage(vk::PipelineStageFlagBits2::eColorAttachmentOutput)
            .set_src(this->m_image);
    ImageWriter::transition_image(transition_info, handles, pool);
}

void DrawImage::to_general_image(VulkanHandles& handles, CommandPool& pool) {
    auto transition_info =
        ImageTransitionDescriptor{}
            .set_dst_access(vk::AccessFlagBits2::eMemoryWrite)
            .set_dst_aspect(vk::ImageAspectFlagBits::eColor)
            .set_dst_layout(vk::ImageLayout::eGeneral)
            .set_dst_queue_family(handles.graphics_queue.queue_family)
            .set_dst_stage(vk::PipelineStageFlagBits2::eAllCommands)
            .set_src(this->m_image);
    ImageWriter::transition_image(transition_info, handles, pool);
}

void DrawImage::destroy(VulkanHandles& handles, VmaAllocator allocator) {
    this->m_image.destroy(handles, allocator);
}
