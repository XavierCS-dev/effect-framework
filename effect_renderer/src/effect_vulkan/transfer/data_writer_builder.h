#ifndef EFFECT_VULKAN_DATA_WRITER_BUILDER_H
#define EFFECT_VULKAN_DATA_WRITER_BUILDER_H

#include "effect_vulkan/transfer/data_writer.h"
namespace effect::api::vulkan {

class DataWriterBuilder {
  public:
    DataWriter build(const Device& device);

  private:
};
} // namespace effect::api::vulkan

#endif
