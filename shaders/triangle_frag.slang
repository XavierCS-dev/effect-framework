struct VertexOutput {
    float2 uv;
    float4 sv_position : SV_Position;
};

struct PushConstants {
    [[vk::offset(24)]]
    uint texture_idx;
    [[vk::offset(28)]]
    uint sampler_idx;
};

[[vk::push_constant]]
ConstantBuffer<PushConstants> pconstants;

[[vk::binding(0, 0)]]
SamplerState[] samplers;
[[vk::binding(1, 0)]]
Texture2D[] textures;

[shader("fragment")]
float4 fragMain(VertexOutput inVert) : SV_Target
{
    SamplerState sampler = samplers[NonUniformResourceIndex(pconstants.sampler_idx)];
    Texture2D texture = textures[NonUniformResourceIndex(pconstants.texture_idx)];

    return texture.Sample(sampler, inVert.uv);
    // return float4(1.0, 1.0, 1.0, 1.0);
}

