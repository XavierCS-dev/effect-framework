#include "effect_engine/engine/engine_handle.h"
#include "effect_engine/game/game_api.h"
#include <engine_util/dynamic_lib/lib_loader.hpp>
#include <expected>
#include <filesystem>
#include <print>

#ifdef WIN32
#include <libloaderapi.h>
#include <windows.h>

std::expected<EfeGameAPI, std::string> load_lib(std::filesystem::path path) {
    path.replace_extension(".dll");
    void* handle{LoadLibraryA(path.c_str())};
    if (!handle) {
        return std::unexpected{GetLastError()};
    }
    GetLastError();

    void* object{GetProcAddress(handle, "init_game")};
    if (!object) {
        return std::unexpected(GetLastError());
    }

    auto game_api = EfeGameAPI{};
    game_api.handle = handle;
    game_api.init_game =
        reinterpret_cast<void (*)(EfeEngineHandle*, EfeEngineAPI*)>(object);
    return game_api;
}

void unload_lib(EfeGameAPI& game_api) { FreeLibrary(game_api.handle); }

#else
#include <dlfcn.h>

std::expected<EfeGameAPI, std::string> load_lib(std::filesystem::path path) {
    path.replace_extension(".so");
    void* handle{dlopen(path.c_str(), RTLD_LAZY)};
    if (!handle) {
        return std::unexpected{dlerror()};
    }
    dlerror();

    void* object{dlsym(handle, "init_game")};
    if (!object) {
        return std::unexpected(dlerror());
    }

    auto game_api = EfeGameAPI{};
    game_api.handle = handle;
    game_api.init_game =
        reinterpret_cast<void (*)(EfeEngineHandle*, EfeEngineAPI*)>(object);
    return game_api;
}

void unload_lib(EfeGameAPI& game_api) { dlclose(game_api.handle); }

#endif

using namespace effect::engine;

EfeGameAPI effect::engine::load_game_lib(std::filesystem::path path) {
    return load_lib(path).value();
}

void effect::engine::unload_game_lib(EfeGameAPI game_api) {
    unload_lib(game_api);
}
