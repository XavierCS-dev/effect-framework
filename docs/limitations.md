# Shader bindings:

For graphics pipelines the following bindings are provided:

## Vertex
None

## Fragment

Binding 0, Descriptor 0
Sampler descriptor array

Binding 1, Descriptor 0
Texture descriptor array

Binding 0 Descriptor 1
Colour attachment array

Binding 1, Descriptor 1
Depth attachment array

# Descriptor Limits

Images: 16000
Samplers: 16000
Colour Attachments: 1000
Depth Attachments: 1000


# Using Buffers

Buffers are not bound using descriptors apart from index buffers.

To use a buffer, you must pass its address to the shader. The recommended
way of doing this is via push constants.

# Updating the swapchain info

When updating swapchain info, attachments that are scaled via the swapchain will be updated.
This will apply likewise when updating the viewport information.

However, what will not happen are updates to the formats of colour attachments. This
is currently unsupported due to complexity
