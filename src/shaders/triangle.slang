struct VertexOutput {
    float2 uv;
    float4 sv_position : SV_Position;
    uint texture_idx;
    uint sampler_idx;
};

struct Vertex {
    float3 position;
    float uv_x;
    float uv_y;
    uint texture_idx; // needed until draw indirect is being used
    uint sampler_idx;
};

struct EntityData {
    float4x4 transformation;  
};

// Is uniform data
struct SceneData {
  float4x4 projection;
  float4x4 view;
  double4x4 _padding;
};

[[vk::binding(0, 0)]]
SceneData scene_data;


[shader("vertex")]
VertexOutput vertMain(uint vid : SV_VertexID, uint iid: SV_InstanceID, uniform Vertex* vertices, uniform EntityData* entity_data) {
    VertexOutput output;
    Vertex vertex = vertices[vid];
    EntityData entity = entity_data[iid];
    output.sv_position = mul(scene_data.projection, mul(scene_data.view, mul(entity.transformation, float4(vertex.position, 1.0))));
    output.uv = float2(vertex.uv_x, vertex.uv_y);
    output.texture_idx = vertex.texture_idx;
    output.sampler_idx = vertex.sampler_idx;
    return output;
}


[[vk::binding(0, 1)]]
SamplerState[] samplers;
[[vk::binding(1, 1)]]
Texture2D[] textures;

[shader("fragment")]
float4 fragMain(VertexOutput inVert) : SV_Target
{
    SamplerState sampler = samplers[NonUniformResourceIndex(inVert.sampler_idx)];
    Texture2D texture = textures[NonUniformResourceIndex(inVert.texture_idx)];
    return texture.Sample(sampler, inVert.uv);
}
