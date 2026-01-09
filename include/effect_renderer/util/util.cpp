#include "effect/debug/logger.h"
#include "util.h"
#include <filesystem>
#include <format>
#include <fstream>
#include <ios>
#include <vulkan/vulkan_to_string.hpp>

using namespace effect::util;

std::vector<uint32_t> effect::util::as_bytes(std::string file_path) {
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
