struct VertexOutput {
    float2 uv;
    float4 sv_position : SV_Position;
};

struct Vertex {
    float3 position;
};

struct EntityData {
    float4x4 transformation;
};

struct SceneData {
  float4x4 projection;
  float4x4 view;
};

struct PushConstants {
    float2* m_uv_data;
    EntityData* entity_data;
    SceneData* scene_data;
    float2 sprite_dims;
    uint32_t uv_index;
};

static Vertex[] vertices = {{1.0, 1.0, 1.0}, {0.0, 1.0, 1.0}, {0.0, 0.0, 1.0}, {1.0, 0.0, 1.0}};

[[vk::push_constant]]
ConstantBuffer<PushConstants> pconstants;

[shader("vertex")]
VertexOutput vertMain(uint vid : SV_VulkanVertexID, uint iid: SV_VulkanInstanceID) {
    VertexOutput output;
    Vertex vertex = vertices[vid];
    vertex.position.xy *= pconstants.sprite_dims;
    EntityData entity = pconstants.entity_data[iid];
    output.sv_position = mul(pconstants.scene_data.projection, mul(pconstants.scene_data.view, mul(entity.transformation, float4(vertex.position, 1.0))));
    output.uv = pconstants.m_uv_data[pconstants.uv_index * 4 + vid];
    return output;
}
