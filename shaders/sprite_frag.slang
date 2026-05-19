struct VertexOutput {
    float2 uv;
    float4 sv_position : SV_Position;
};

struct PushConstants {
    [[vk::offset(40)]]
    uint32_t texture_idx;
    [[vk::offset(44)]]
    uint32_t sampler_idx;
};

[[vk::push_constant]]
ConstantBuffer<PushConstants> pconstants;

[[vk::binding(0, 0)]]
SamplerState sampler;
[[vk::binding(1, 0)]]
Texture2D[] textures;

[shader("fragment")]
float4 fragMain(VertexOutput in_vert) : SV_Target
{
    Texture2D texture = textures[NonUniformResourceIndex(pconstants.texture_idx)];
    float4 tex = texture.Sample(sampler, in_vert.uv);
    return tex;
}

