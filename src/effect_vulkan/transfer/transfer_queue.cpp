#include "effect_vulkan/transfer/transfer_queue.h"

using namespace effect::api::vulkan;

void TransferQueue::submit() {
    // get old target index
    // Set target index to += 2.

    // Spin up main transfer thread

    // Distribute all direct transfers in child threads, for now will just be 1
    // thread serial until threadpool is available. .
    // join on the threads (single thread initially)
    // Set semaphore to increase old target index by 1,
    // so it should match the target index.

    // Run indirect transfers all in one submit.
    // Barrier to make the host writes visible.
    // barriers for indirect writes will be sorted by job lambda
    // Set semaphore to increase old target index by 1 again.
    // graphics queue waits on this to finish

    // main transfer thread winds down
}
