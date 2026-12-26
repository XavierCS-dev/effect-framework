#ifndef EFFECT_COMMON_UTIL_HPP
#define EFFECT_COMMON_UTIL_HPP

#include <cstring>
#include <effect_common/debug/logger.hpp>
#include <filesystem>
#include <fstream>
#include <memory>
#include <string>
#include <vector>

namespace effect::util {
std::vector<uint32_t> file_as_bytes(std::string file_path);

inline std::vector<uint32_t> file_as_bytes(std::string file_path) {
    auto file_size = std::filesystem::file_size(file_path);
    std::vector<uint32_t> bytes(file_size / 4);
    auto file_data = std::ifstream{file_path, std::ios_base::binary};
    if (file_data.fail() || file_data.bad()) {
        effect::log_err(std::format("Failed to open {}", file_path),
                        std::source_location::current(), true);
    }
    file_data.read(reinterpret_cast<char*>(bytes.data()), file_size);

    if (file_data.fail() || file_data.bad()) {
        effect::log_err(std::format("Failed to read data from {}", file_path),
                        std::source_location::current(), true);
    }

    file_data.close();
    return bytes;
}

inline float get_resolution_scale(uint32_t base_width, uint32_t base_height,
                                  uint32_t target_width,
                                  uint32_t target_height) {
    float width_scale = static_cast<float>(target_width) / base_width;
    float height_scale = static_cast<float>(target_height) / base_height;
    return width_scale > height_scale ? height_scale : width_scale;
}

template <typename T> std::vector<std::byte> to_bytes(const T& data) {
    std::vector<std::byte> bytes(sizeof(T));
    std::memcpy(bytes.data(), std::addressof(data), sizeof(T));
    return bytes;
};

} // namespace effect::util

#endif
