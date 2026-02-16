#include "effect_common/debug/logger.hpp"
#include "effect_engine/engine/engine_handle.h"
#include "effect_engine/game/game_api.h"
#include <engine_util/dynamic_lib/lib_loader.hpp>
#include <expected>
#include <filesystem>
#include <optional>

#ifdef WIN32
#include <format>
#include <libloaderapi.h>
#include <windows.h>

void* open_lib(std::filesystem::path path) {
    path.replace_extension(".dll");
    return LoadLibraryA(path.c_str());
}

void unload_lib(void* handle) { FreeLibrary(handle); }

GameFuncPtr get_func(void* handle, const char* function_name) {
    return reinterpret_cast<GameFuncPtr>(GetProcAddress(handle, function_name));
}

AppInitPtr get_init_func(void* handle, const char* function_name) {
    return reinterpret_cast<AppInitPtr>(GetProcAddress(handle, function_name));
}

std::optional<std::string> get_lib_error() {
    if (auto error = GetLastError()) {
        return std::format("{}", error);
    } else {
        return std::nullopt;
    }
}

#else
#include <dlfcn.h>
void* open_lib(std::filesystem::path path) {
    path.replace_extension(".so");
    return dlopen(path.c_str(), RTLD_LAZY);
}

void unload_lib(void* handle) { dlclose(handle); }

GameFuncPtr get_func(void* handle, const char* function_name) {
    return reinterpret_cast<GameFuncPtr>(dlsym(handle, function_name));
}

AppInitPtr get_init_func(void* handle, const char* function_name) {
    return reinterpret_cast<AppInitPtr>(dlsym(handle, function_name));
}

std::optional<std::string> get_lib_error() {
    if (auto error = dlerror()) {
        return error;
    } else {
        return std::nullopt;
    }
}

#endif

std::expected<EfeGameAPI, std::string> load_lib(std::filesystem::path path) {
    auto game_api = EfeGameAPI{};
    game_api.handle = open_lib(path);
    if (auto error = get_lib_error()) {
        return std::unexpected{error.value()};
    }

    game_api.init_app = get_init_func(game_api.handle, "init_app");
    if (auto error = get_lib_error()) {
        unload_lib(game_api.handle);
        game_api.handle = nullptr;
        return std::unexpected(error.value());
    }

    game_api.init_game = get_func(game_api.handle, "init_game");
    if (auto error = get_lib_error()) {
        unload_lib(game_api.handle);
        game_api.handle = nullptr;
        return std::unexpected(error.value());
    }

    game_api.run_game = get_func(game_api.handle, "run_game");
    if (auto error = get_lib_error()) {
        unload_lib(game_api.handle);
        game_api.handle = nullptr;
        return std::unexpected(error.value());
    }

    game_api.cleanup_game = get_func(game_api.handle, "cleanup_game");
    if (auto error = get_lib_error()) {
        unload_lib(game_api.handle);
        game_api.handle = nullptr;
        return std::unexpected(error.value());
    }

    return game_api;
}

void unload_lib(EfeGameAPI& game_api) { unload_lib(game_api.handle); }

using namespace effect::engine;

EfeGameAPI effect::engine::load_game_lib(std::filesystem::path path) {
    auto lib = load_lib(path);
    if (!lib.has_value()) {
        effect::log_err(lib.error(), std::source_location::current(), true);
    }
    return load_lib(path).value();
}

void effect::engine::unload_game_lib(EfeGameAPI game_api) {
    unload_lib(game_api);
}
