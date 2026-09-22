#ifndef EFFECT_RENDERER_LIMITS_HPP
#define EFFECT_RENDERER_LIMITS_HPP

#include <cstdint>
namespace effect::renderer::limits {
/// The maximum number of Samplers that can be bound at any given time
const uint32_t MAX_SAMPLERS = 16000;
/// The maximum number of Textures that can be bound at any given time
const uint32_t MAX_TEXTURES = 16000;
/// The maximum number of Colour Attachments that can be bound at any given
/// time
const uint32_t MAX_COLOUR_ATTACHMENTS = 2000;
/// The maximum number of Deoth Attachments that can be bound at any given
/// time
const uint32_t MAX_DEPTH_ATTACHMENTS = 2000;

/// Images / textures that can be loaded as a storage image
const uint32_t MAX_STORAGE_IMAGES = 32000;

} // namespace effect::renderer::limits

#endif
