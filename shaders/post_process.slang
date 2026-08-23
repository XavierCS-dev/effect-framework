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


[[vk::binding(0, 1)]]
SubpassInput draw_image;

[shader("fragment")]
float4 frag_main(VertexOutput inVert) : SV_Target
{
    return draw_image.SubpassLoad();
}

