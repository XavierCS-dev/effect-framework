static float2 uv[3] = float2[](
    float2(0.0, 0.0),
    float2(0.0, 2.0),
    float2(2.0, 0.0),
);

static float2 position[3] = float2[](
    float2(-1.0, 1.0),
    float2(-1.0, -3.0),
    float2(3.0, 1.0),
);

struct VertexOutput {
    float2 uv;
    float4 sv_position : SV_Position;
};

[shader("vertex")]
VertexOutput vert_main(uint vid : SV_VertexID) {
    VertexOutput output;
    output.sv_position = float4(position[vid], 0.0, 1.0);
    output.uv = uv[vid];
    return output;
}


[[vk::binding(0, 0)]]
SamplerState[] samplers;
[[vk::binding(1, 0)]]
Texture2D[] textures;

[[vk::binding(0, 1)]]
SubpassInput[] colour_attachments;
[[vk::binding(1, 1)]]
SubpassInput[] depth_attachments;


struct PushConstantsFrag {
    uint32_t draw_image_idx;
};

[[vk::push_constant]]
ConstantBuffer<PushConstantsFrag> pushf;

[shader("fragment")]
float4 frag_main(VertexOutput inVert) : SV_Target
{
    return colour_attachments[pushf.draw_image_idx].SubpassLoad();
}

