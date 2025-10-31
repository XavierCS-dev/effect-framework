static float2 uv[3] = float2[](
    float2(0.0, 0.0),
    float2(0.0, 2.0),
    float2(2.0, 0.0),
);

static float2 position[3] = float2[](
    float2(-1.0, -1.0),
    float2(-1.0, 3.0),
    float2(3.0, -1.0),
);

struct VertexOutput {
    float2 uv;
    float4 sv_position : SV_Position;
};

[shader("vertex")]
VertexOutput vertMain(uint vid : SV_VertexID) {
    VertexOutput output;
    output.sv_position = float4(position[vid], 0.0, 1.0);
    output.uv = uv[vid];
    return output;
}


struct PostProcessData {
    // slang knows to give this a binding because you can bind sampler2Ds in vulkan
    // if you put a float here, it would be ignored by ParameterBlock, because there is no binding to a float in vulkan
    Sampler2D draw_image;
};

ParameterBlock<PostProcessData> post_data;

[shader("fragment")]
float4 fragMain(VertexOutput inVert) : SV_Target
{
    return post_data.draw_image.Sample(inVert.uv);
}

