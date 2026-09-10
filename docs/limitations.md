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

# Using the rendergraph

The rendergraph only synchronises what you properly declare and add to passes. If you misuse resources in passes where they
are not synchronised, it is on you to deal with the consequences.

# Camera and coordinate spaces.

A left handed coordinate system is used, +y is up, +x is right, +z is into the screen achieved by flipping the vulkan viewport. Reverse depth is utilised,
and the near and far planes are swap to compensate

# Using the renderer

`renderer->begin_frame()` and `renderer->end_frame()` must be called at the begging and end of every frame. The consequences of not doing so are on you.

# Error handling.

Currently major errors simply print to stdout and abort. The plan is to switch to either exceptions or expected / optional.

# Queue families

The first suitable queue family is chosen.

# Disclaimer

There are no guarantees of quality, correctness, security, timely bugfixes or any other possible expectations
