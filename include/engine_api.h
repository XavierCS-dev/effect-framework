#ifndef EFFECT_ENGINE_API_H
#define EFFECT_ENGINE_API_H

#ifdef __cplusplus
extern "C" {
#endif

typedef struct Renderer Renderer;

typedef enum RendererStatus {
    SUCCESS,
    FAILURE,
    PARTIAL_SUCCESS
} RendererStatus;

Renderer *engine_init();

/*
Now, what to do with this.. I will need some way to manage input state
The problem is that the input is done by SDL which is here in C++
So I will need to send state over to rust over what is being pressed
*/
void engine_run(Renderer *renderer);

/*
The problem is where to store the mesh buffers and how to write to them.
I think I will need a seperate system from managing meshes on a GPU level
that operates in C++
*/
RendererStatus engine_draw(Renderer *renderer);

int engine_destroy(Renderer *renderer);

#ifdef __cplusplus
}
#endif

#endif
