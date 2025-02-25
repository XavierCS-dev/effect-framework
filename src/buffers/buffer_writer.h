#ifndef EFFECT_BUFFER_WRITER_H
#define EFFECT_BUFFER_WRITER_H

namespace effect {

// Buffer writer will management writing to buffers, copying between buffers
// and resizing buffers...
// Will need to make it a "friend" of buffer
// Chosen to do it this way as I don't want each class to become too bloated
class BufferWriter {};

} // namespace effect

#endif
