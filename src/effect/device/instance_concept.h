#ifndef EFFECT_EFFECT_INSTANCE_CONCEPT_H
#define EFFECT_EFFECT_INSTANCE_CONCEPT_H

namespace effect {

template <typename T>
concept InstanceType = requires(T a) { a.destroy(); };

} // namespace effect

#endif
