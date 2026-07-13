#include "effect_renderer/rendergraph/rendergraph.hpp"
#include "effect_vulkan/data/render_data.hpp"
#include <algorithm>
#include <print>
#include <string>
#include <string_view>
#include <unordered_map>
#include <vector>

using namespace effect::renderer;

void RenderGraph::add_image(const ImageResource& image) {
    m_image_resources.insert({std::string(image.name), image});
}

void RenderGraph::add_buffer(const BufferResource& buffer) {
    m_buffer_resources.insert({std::string(buffer.name), buffer});
}

void RenderGraph::add_pipeline(const PipelineResource& pipeline) {
    m_pipeline_resources.insert({std::string(pipeline.name), pipeline});
}

void RenderGraph::add_sampler(const SamplerResource& sampler) {
    m_sampler_resources.insert({std::string(sampler.name), sampler});
}

void RenderGraph::add_pass(const RenderPass& pass) { m_passes.push_back(pass); }

void RenderGraph::compile(vulkan::RenderData& render_data) {

    // TODO: Optimise by reducing copies of strings etc
    auto& _ = render_data;

    std::unordered_map<std::string_view, Node> nodes{};
    nodes.reserve(m_passes.size());

    std::unordered_set<std::string_view> inputs{};
    std::unordered_set<std::string_view> outputs{};
    for (auto& pass : m_passes) {
        for (auto& input : pass.inputs) {
            inputs.insert(input.name);
        }
        for (auto& output : pass.outputs) {
            outputs.insert(output.name);
        }
        nodes.insert(
            {pass.name,
             {.inputs = inputs, .outputs = outputs, .dependencies = {}}});
        inputs.clear();
        outputs.clear();
    }

    // This could probably be sped up with dynamic programming techniques /
    // memoisation
    for (auto& [key, node] : nodes) {
        for (auto& [sub_key, sub_node] : nodes) {
            for (auto& input : node.inputs) {
                if (sub_node.outputs.contains(input)) {
                    node.dependencies.insert(sub_key);
                    break;
                }
            }
        }
    }

    // TODO: Flatten graph with traversal algorithm

    for (auto& [key, node] : nodes) {
        std::println("Node: {}", key);
        for (auto& dep : node.dependencies) {
            std::println("Dependency: {}", dep);
        }
    }

    // First, must assemble a directed acylical graph based on resource
    // dependencies (inputs and outputs). Next, traverse the draph (with cycle
    // detection to get final order)
    //
    // Problem, what happens if two passes depend on the same resource? This is
    // an issue because one pass may transform the resource to have a different
    // name, how do we know that transfer is occuring? You could say if the
    // resource in the output is not in the output, the resource must have been
    // transformed. But what if there are two inputs and one has been
    // transformed but the other hasn't, how do we know which one was
    // transformed? Read/write specifications!
    //
    // Pipelines and samplers are assumped to be always read only, therefore
    // they don't need to be considered
    //
    // Another thing, when creating a renderpass, user specifies inputs and
    // outputs only via their name, this is problematic as it tells us nothing
    // about the type which we need to know, therefore, resource type enum is
    // needed
    //
    // Samplers will be bound for the user
}
