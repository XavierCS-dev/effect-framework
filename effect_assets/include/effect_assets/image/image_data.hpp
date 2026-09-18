#ifndef EFFECT_ASSETS_IMAGE_DATA_HPP
#define EFFECT_ASSETS_IMAGE_DATA_HPP

#include <cstddef>
#include <cstdint>
#include <cstdlib>
#include <utility>
namespace effect::assets {

class ImageData {
  public:
    const std::byte* data() const { return m_data; }
    uint32_t width() const { return m_width; }
    uint32_t height() const { return m_height; }
    uint32_t channels() const { return m_channels; }
    bool alive() const { return m_alive; }
    int channel_byte_depth() const { return 1; }

    ImageData(std::byte* data, int width, int height, int channels)
        : m_data{data}, m_width{static_cast<uint32_t>(width)},
          m_height{static_cast<uint32_t>(height)},
          m_channels{static_cast<uint32_t>(channels)} {}

    ImageData(const ImageData&) = delete;
    ImageData& operator=(const ImageData&) = delete;

    ImageData(ImageData&& other)
        : m_data{std::exchange(other.m_data, nullptr)}, m_width{other.m_width},
          m_height{other.m_height}, m_channels{other.m_channels},
          m_alive{std::exchange(other.m_alive, false)} {}

    ImageData& operator=(ImageData&& other) {
        std::swap(m_data, other.m_data);
        std::swap(m_width, other.m_width);
        std::swap(m_channels, other.m_channels);
        std::swap(m_alive, other.m_alive);
        return *this;
    }

    ~ImageData() {
        std::free(m_data);
        m_data = nullptr;
        m_width = 0;
        m_height = 0;
        m_channels = 0;
        m_alive = false;
    }

  private:
    std::byte* m_data{};
    uint32_t m_width{};
    uint32_t m_height{};
    uint32_t m_channels{};
    bool m_alive{true};
};

} // namespace effect::assets

#endif
