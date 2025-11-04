static float2 positions[3] = float2[](
    float2(0.0, -0.5),
    float2(-0.5, 0.5),
    float2(0.5, 0.5),
);

static float3 colors[3] = float3[](
    float3(1.0, 0.0, 0.0),
    float3(0.0, 0.0, 1.0),
    float3(0.0, 1.0, 0.0),
);

struct VertexOutput {
    float4 color;
    float4 sv_position : SV_Position;
};

struct Vertex {
    float4 colour;
    float3 position;
};

[shader("vertex")]
VertexOutput vertMain(uint vid : SV_VertexID, uniform float4x4 projection, uniform Vertex* vertices) {
    VertexOutput output;
    output.sv_position = mul(projection, float4(vertices[vid].position, 1.0));
    output.color = vertices[vid].colour;
    return output;
}

[shader("fragment")]
float4 fragMain(VertexOutput inVert) : SV_Target
{
    float4 color = inVert.color;
    return color;
}
