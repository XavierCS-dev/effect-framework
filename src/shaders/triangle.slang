struct VertexOutput {
    float2 uv;
    float4 sv_position : SV_Position;
};

struct Vertex {
    float3 position;
    float uv_x;
    float uv_y;
};

[shader("vertex")]
VertexOutput vertMain(uint vid : SV_VertexID, uniform float4x4 projection, uniform Vertex* vertices) {
    VertexOutput output;
    output.sv_position = mul(projection, float4(vertices[vid].position, 1.0));
    output.uv = float2(vertices[vid].uv_x, vertices[vid].uv_y);
    return output;
}


struct DrawData {
    Sampler2D texture;
}

ParameterBlock<DrawData> draw_data;

[shader("fragment")]
float4 fragMain(VertexOutput inVert) : SV_Target
{
    return draw_data.texture.Sample(inVert.uv);
}
