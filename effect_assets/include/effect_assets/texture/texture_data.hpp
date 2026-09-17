#ifndef EFFECT_ASSETS_TEXTURE_DATA_HPP
#define EFFECT_ASSETS_TEXTURE_DATA_HPP

#include <cstddef>
#include <cstdlib>
#include <utility>
namespace effect::assets {

class TextureData {
  public:
    const std::byte* data() const { return m_data; }
    int width() const { return m_width; }
    int height() const { return m_height; }
    int channels() const { return m_channels; }
    bool alive() const { return m_alive; }

    TextureData(std::byte* data, int width, int height, int channels)
        : m_data{data}, m_width{width}, m_height{height}, m_channels{channels} {
    }

    TextureData(const TextureData&) = delete;
    TextureData& operator=(const TextureData&) = delete;

    TextureData(TextureData&& other)
        : m_data{std::exchange(other.m_data, nullptr)}, m_width{other.m_width},
          m_height{other.m_height}, m_channels{other.m_channels},
          m_alive{std::exchange(other.m_alive, false)} {}

    TextureData& operator=(TextureData&& other) {
        std::swap(m_data, other.m_data);
        std::swap(m_width, other.m_width);
        std::swap(m_channels, other.m_channels);
        std::swap(m_alive, other.m_alive);
        return *this;
    }

    ~TextureData() {
        std::free(m_data);
        m_data = nullptr;
        m_width = 0;
        m_height = 0;
        m_channels = 0;
        m_alive = false;
    }

  private:
    std::byte* m_data{};
    int m_width{};
    int m_height{};
    int m_channels{};
    bool m_alive{true};
};

} // namespace effect::assets

#endif
