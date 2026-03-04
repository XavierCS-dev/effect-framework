struct VertexOutput {
    float2 uv;
    float4 sv_position : SV_Position;
};

struct Vertex {
    float3 position;
    float uv_x;
    float uv_y;
};

struct EntityData {
    float4x4 transformation;  
};


// Is uniform data
struct SceneData {
  float4x4 projection;
  float4x4 view;
  float4x4 _padding;
  float4x4 __padding;
};

struct PushConstants {
    Vertex* vertices;
    EntityData* entity_data;
    SceneData* scene_data;
};

[[vk::push_constant]]
ConstantBuffer<PushConstants> pconstants;

[shader("vertex")]
VertexOutput vertMain(uint vid : SV_VulkanVertexID, uint iid: SV_VulkanInstanceID) {
    VertexOutput output;
    Vertex vertex = pconstants.vertices[vid];
    EntityData entity = pconstants.entity_data[iid];
    output.sv_position = mul(pconstants.scene_data.projection, mul(pconstants.scene_data.view, mul(entity.transformation, float4(vertex.position, 1.0))));
    output.uv = float2(vertex.uv_x, vertex.uv_y);
    return output;
}
