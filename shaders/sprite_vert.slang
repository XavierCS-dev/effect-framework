struct VertexOutput {
    float2 uv;
    float4 sv_position : SV_Position;
};

struct Vertex {
    float3 position;
};

struct EntityData {
    float4x4 transformation;
    float2 uv;
};

struct SceneData {
  float4x4 projection;
  float4x4 view;
};

struct PushConstants {
    EntityData* entity_data;
    SceneData* scene_data;
};

static Vertex[] vertices = {{0.5, 0.5, 0.0}, {-0.5, 0.5, 0.0}, {-0.5, -0.5, 0.0}, {0.5, -0.5, 0.0}};

[[vk::push_constant]]
ConstantBuffer<PushConstants> pconstants;

[shader("vertex")]
VertexOutput vertMain(uint vid : SV_VulkanVertexID, uint iid: SV_VulkanInstanceID) {
    VertexOutput output;
    Vertex vertex = vertices[vid];
    EntityData entity = pconstants.entity_data[iid];
    output.sv_position = mul(pconstants.scene_data.projection, mul(pconstants.scene_data.view, mul(entity.transformation, float4(vertex.position, 1.0))));
    output.uv = float2(entity.uv.x, entity.uv.y);
    return output;
}
