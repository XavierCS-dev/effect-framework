#include "engine_builder.h"

namespace effect {

Engine2DBuilder &Engine2DBuilder::set_app_name(std::string app_name) {
    this->app_name = app_name;
    return *this;
}
Engine2DBuilder &Engine2DBuilder::set_vulkan_11_features(
    vk::PhysicalDeviceVulkan11Features features) {
    this->vulkan_11_features = features;
    return *this;
}
Engine2DBuilder &Engine2DBuilder::set_vulkan_12_features(
    vk::PhysicalDeviceVulkan12Features features) {
    this->vulkan_12_features = features;
    return *this;
}
Engine2DBuilder &Engine2DBuilder::set_vulkan_13_features(
    vk::PhysicalDeviceVulkan13Features features) {
    this->vulkan_13_features = features;
    return *this;
}
Engine2DBuilder &Engine2DBuilder::set_validation_layers(bool enabled) {
    this->validation_layers = enabled;
    return *this;
}
Engine2DBuilder &
Engine2DBuilder::set_window_dimensions(PhysicalSize dimensions) {
    this->window_dimensions = dimensions;
    return *this;
}
Engine2DBuilder &
Engine2DBuilder::set_present_mode(vk::PresentModeKHR present_mode) {
    this->present_mode = present_mode;
    return *this;
}
Engine2D build();

} // namespace effect
