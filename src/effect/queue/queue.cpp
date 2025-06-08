#include "effect/queue/queue.h"
#include "effect_vulkan/queue/queue.h"

using namespace effect;

template <QueueType Q> void Queue<Q>::destroy() { m_queue.destroy(); }

namespace effect {
template class Queue<api::vulkan::Queue>;
}
