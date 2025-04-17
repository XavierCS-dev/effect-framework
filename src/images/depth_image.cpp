#include "depth_image.h"
#include "command_pool.h"
#include "image.h"
#include "image_descriptors.h"
#include "image_writer.h"
#include "vulkan_handles.h"

using namespace effect;

void DepthImage::destroy(VulkanHandles& handles, VmaAllocator allocator) {
    m_image.destroy(handles, allocator);
}

void DepthImage::transition(CommandPool& pool) {
    m_image.m_layout = vk::ImageLayout::eUndefined;
    m_image.m_stage_flags = vk::PipelineStageFlagBits2::eLateFragmentTests |
                            vk::PipelineStageFlagBits2::eEarlyFragmentTests;
    m_image.m_access_flags = vk::AccessFlagBits2::eDepthStencilAttachmentRead |
                             vk::AccessFlagBits2::eDepthStencilAttachmentWrite;
    auto transition_info =
        ImageTransitionDescriptor{}
            .set_dst_layout(vk::ImageLayout::eDepthAttachmentOptimal)
            .set_dst_access(vk::AccessFlagBits2::eTransferWrite)
            .set_dst_aspect(vk::ImageAspectFlagBits::eDepth)
            .set_dst_stage(vk::PipelineStageFlagBits2::eTransfer)
            .set_src(m_image);
    ImageWriter::transition_image(transition_info, pool);
}
