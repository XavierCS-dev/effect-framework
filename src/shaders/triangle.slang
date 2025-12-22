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


struct PushConstants {
    Vertex* vertices;
    EntityData* entity_data;
    uint texture_idx;
    uint sampler_idx;
};

[vk::push_constant]
uniform ConstantBuffer<PushConstants> push_constants;

// Is uniform data
struct SceneData {
  float4x4 projection;
  float4x4 view;
  double4x4 _padding;
};

[[vk::binding(0, 0)]]
ConstantBuffer<SceneData> scene_data;


[shader("vertex")]
VertexOutput vertMain(uint vid : SV_VertexID, uint iid: SV_InstanceID) {
    VertexOutput output;
    Vertex vertex = push_constants.vertices[vid];
    EntityData entity = push_constants.entity_data[iid];
    output.sv_position = mul(scene_data.projection, mul(scene_data.view, mul(entity.transformation, float4(vertex.position, 1.0))));
    output.uv = float2(vertex.uv_x, vertex.uv_y);
    return output;
}


[[vk::binding(0, 1)]]
SamplerState[] samplers;
[[vk::binding(1, 1)]]
Texture2D[] textures;

[shader("fragment")]
float4 fragMain(VertexOutput inVert) : SV_Target
{
    SamplerState sampler = samplers[NonUniformResourceIndex(push_constants.sampler_idx)];
    Texture2D texture = textures[NonUniformResourceIndex(push_constants.texture_idx)];

    return texture.Sample(sampler, inVert.uv);
    /* if (push_constants.texture_idx == 0) {
        return float4(1.0, 0.0, 0.0, 1.0);
    } else if (push_constants.texture_idx == 1) {
        return float4(0.0, 1.0, 0.0, 1.0);
    } else if (push_constants.texture_idx == 2) {
        return float4(0.0, 0.0, 1.0, 1.0);
    } else {
        return float4(1.0, 1.0, 0.0, 1.0);
    }*/
}
