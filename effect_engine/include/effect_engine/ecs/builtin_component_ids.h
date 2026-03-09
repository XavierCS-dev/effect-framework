#ifndef EFFECT_ENGINE_BUILTIN_COMPONENT_IDS_H
#define EFFECT_ENGINE_BUILTIN_COMPONENT_IDS_H

#ifdef __cplusplus
extern "C" {
#endif

enum EfeEcsBuiltInCompID {
    EFE_ECS_COMP_ID_TRANSFORM = 0,
    EFE_ECS_COMP_ID_MESH,
    __EFE_ECS_RENDER_COMP_END,
};

const int EFE_ECS_RENDER_COMP_COUNT = __EFE_ECS_RENDER_COMP_END;

#ifdef __cplusplus
}
#endif

#endif
