#include "engine_core/engine/engine_handler.hpp"
#include <filesystem>
#include <print>

using namespace effect::engine;

extern "C" {

void EfeEngineSetCameraSpeed(EfeEngineHandle* engine_handle, float speed) {
    engine_handle->engine.set_camera_speed(speed);
}

void EfeEngineLoadGLTF(EfeEngineHandle* engine, const char* path,
                       EfeModelAssetID id) {
    std::filesystem::path cpp_path = path;
    engine->engine.load_gltf(cpp_path, id);
}

void EfeEngineUnloadGLTF(EfeEngineHandle* engine, EfeModelAssetID id) {
    engine->engine.unload_gltf(id);
}

void EfeEngineLoadMesh(EfeEngineHandle* engine, const char* mesh_name,
                       EfeModelAssetID asset_id, EfeMeshID mesh_id) {
    engine->engine.load_mesh(mesh_name, asset_id, mesh_id);
}
}
