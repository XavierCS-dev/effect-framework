#include "effect_common/debug/logger.hpp"
#include "effect_renderer/rendergraph/rendergraph.hpp"
#include "effect_vulkan/data/render_data.hpp"
#include <algorithm>
#include <format>
#include <print>
#include <stack>
#include <string>
#include <string_view>
#include <unordered_map>
#include <vector>

using namespace effect::renderer;

void RenderGraph::add_resource(std::string_view resource) {
    if (auto [_, inserted] = m_resources.insert(std::string(resource));
        !inserted) {
        effect::log_err(std::format("{} resource already exists!", resource),
                        std::source_location::current(), true);
    }
}

void RenderGraph::add_pass(const RenderPass& pass) {
    if (auto [_, inserted] = m_passes.insert({std::string(pass.name), pass});
        !inserted) {
        effect::log_err(std::format("{} pass already exists!", pass.name),
                        std::source_location::current(), true);
    } else {
        for (auto& output : pass.outputs) {
            if (auto [_, inserted] = m_resource_producers.insert(
                    {std::string(output.name), std::string(pass.name)});
                !inserted) {
                effect::log_err(
                    std::format("{} resource already output by another pass!",
                                output.name),
                    std::source_location::current(), true);
            }
        }
    }
}

void RenderGraph::compile(vulkan::RenderData& render_data) {

    // TODO: Optimise by reducing copies of strings etc
    auto& _ = render_data;

    for (auto& [key, pass] : m_passes) {
        for (auto& output : pass.outputs) {
            if (!m_resources.contains(std::string(output.name))) {
                effect::log_err(
                    std::format("{} pass: {} output was not "
                                "declared with RenderGraph.add_resource!",
                                pass.name, output.name),
                    std::source_location::current(), true);
            }
        }
        for (auto& input : pass.inputs) {
            if (!m_resources.contains(std::string(input.name))) {
                effect::log_err(
                    std::format("{} pass: {} input was not "
                                "declared with RenderGraph.add_resource!",
                                pass.name, input.name),
                    std::source_location::current(), true);
            }
        }
    }

    std::unordered_map<std::string_view, Node> nodes{};
    for (auto& [key, pass] : m_passes) {
        if (pass.outputs.empty()) {
            continue;
        }
        auto node = Node{};
        node.name = key;
        node.dependencies = {};
        for (auto& input : pass.inputs) {
            // If the same pass appears twice for dependent inputs, thats fine,
            // only the first one will be inserted
            node.dependencies.insert(
                m_resource_producers[std::string(input.name)]);
        }
        nodes.insert({node.name, node});
    }

    // storing strings for now just to test order is correct
    std::vector<std::string_view> ordered_jobs{};

    std::unordered_set<std::string_view> node_stack{};
    std::unordered_set<std::string_view> resolved_nodes{};

    std::function<void(Node&)> resolver = [&](Node& node) {
        if (node_stack.contains(node.name)) {
            effect::log_err(std::format("Render graph, Cyclic dependency "
                                        "detected when trying to resolve {}",
                                        node.name),
                            std::source_location::current(), true);
        }
        if (resolved_nodes.contains(node.name)) {
            return;
        }

        node_stack.insert(node.name);

        for (auto& dep : node.dependencies) {
            if (nodes.contains(dep)) {
                resolver(nodes[dep]);
            }
        }
        resolved_nodes.insert(node.name);
        ordered_jobs.push_back(node.name);
        node_stack.erase(node.name);
    };

    for (auto& [key, node] : nodes) {
        resolver(node);
    }

    std::println("Order:");
    for (auto& job : ordered_jobs) {
        std::println("{}", job);
    }
    std::println("{}", ordered_jobs.size());
}
