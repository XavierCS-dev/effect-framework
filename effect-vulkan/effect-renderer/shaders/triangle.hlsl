#pragma shader_stage(vertex)

struct VSOutput {
    float4 position: SV_POSITION;
    [[vk::location(0)]] float3 out_colour: COLOR0;
};

VSOutput main(uint VertexIndex : SV_VertexID)
{
	float3x3 positions = float3x3(
		float3(0, -0.5, 0.5),
		float3(-0.5, 0.5, 0.5),
		float3(0.5, 0.5, 0.5)
	);

	float3x3 colours = float3x3(
		float3(1, 0, 0),
		float3(0, 1, 0),
		float3(0, 0, 1)
	);

    VSOutput output;
    output.position = float4(positions[VertexIndex], 1.0);
    output.out_colour = colours[VertexIndex];
    return output;
}
