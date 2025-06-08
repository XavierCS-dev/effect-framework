#ifndef EFFECT_EFFECT_DEVICE_H
#define EFFECT_EFFECT_DEVICE_H

#include "effect/device/device_concept.h"
#include "effect/device/instance_concept.h"
#include "effect/pipeline/pipeline.h"
#include "effect/pipeline/pipeline_descriptor.h"
#include "effect/queue/queue.h"
#include "effect/queue/queue_concept.h"
#include "effect/queue/queue_descriptor.h"
#include "effect/swapchain/swapchain.h"
#include "effect/swapchain/swapchain_concept.h"
#include "effect/swapchain/swapchain_desc.h"
namespace effect {

template <DeviceType D, SwapchainType S, QueueType Q> class Device {

  public:
    Device(D device) : m_device{device} {}

    Pipeline create_pipeline(PipelineDesc desc);
    Swapchain<S> create_swapchain(SwapchainDesc swapchain_desc);
    Queue<Q> create_queue(QueueDesc queue_desc);
    void create_texture();
    void create_buffer();
    void destroy();
    void destroy_swapchain(Swapchain<S>& swapchain);
    void destroy_queue(Queue<Q>& queue);

  private:
    D m_device;
};
} // namespace effect
#endif
