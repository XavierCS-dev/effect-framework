#include "effect_vulkan/transfer/transfer_queue.h"

using namespace effect::api::vulkan;

void TransferQueue::submit() {
    // if transfer and graphics queue are different, extra sync may be
    // needed....

    // wait on current target
    // get old target index
    // Set target index to += 1

    // Spin up main transfer thread

    // Distribute all direct transfers in child threads, for now will just be 1
    // thread serial until threadpool is available. .
    // join on the threads (single thread initially)
    // so it should match the target index.

    // Run indirect transfers all in one submit.
    // Use provided barriers to make the host writes visible.
    // barriers for indirect writes will be sorted by job lambda
    // Set semaphore to old target index increased by 1.
    // graphics queue waits on this to finish

    // main transfer thread winds down
}
