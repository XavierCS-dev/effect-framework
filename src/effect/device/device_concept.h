#ifndef EFFECT_EFFECT_DEVICE_CONCEPT_H
#define EFFECT_EFFECT_DEVICE_CONCEPT_H

#include "effect/queue/queue_concept.h"
#include "effect/queue/queue_descriptor.h"
#include "effect/swapchain/swapchain_concept.h"
#include "effect/swapchain/swapchain_desc.h"
namespace effect {

template <typename T>
concept DeviceType =
    requires(T a, SwapchainDesc swapchain_desc, QueueDesc queue_desc) {
        a.create_pipeline();
        { a.create_swapchain(swapchain_desc) } -> SwapchainType;
        { a.create_queue(queue_desc) } -> QueueType;
        a.create_texture();
        a.create_pipeline_layout();
        a.create_buffer();
        a.destroy();
        a.destroy_swapchain();
        a.destroy_queue();
    };

} // namespace effect

// https://en.cppreference.com/w/cpp/language/crtp
/*
template <class Derived>
struct Base
{
    void name() { static_cast<Derived*>(this)->impl(); }
protected:
    Base() = default; // prohibits the creation of Base objects, which is UB
};
struct D1 : public Base<D1> { void impl() { std::puts("D1::impl()"); } };
struct D2 : public Base<D2> { void impl() { std::puts("D2::impl()"); } };

#else // C++23 deducing-this syntax

struct Base { void name(this auto&& self) { self.impl(); } };
struct D1 : public Base { void impl() { std::puts("D1::impl()"); } };
struct D2 : public Base { void impl() { std::puts("D2::impl()"); } };

#endif

int main()
{
    D1 d1; d1.name();
    D2 d2; d2.name();
}
*/

#endif
