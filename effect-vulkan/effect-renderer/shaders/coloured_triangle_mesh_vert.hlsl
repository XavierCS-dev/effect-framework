#pragma shader_stage(vertex)

struct VertexIn {
	float4 colour;
	float4 normal;
	float3 position;
	float uv_x;
	float uv_y;
};

struct PushConstants {
	float4x4 render_matrix;
	uint64_t buffer_address;
};

[[vk::push_constant]] PushConstants push_constants;

struct VSOut {
	[[vk::location(0)]] float3 colour: COLOUR0;
	[[vk::location(1)]] float2 uv;
	float4 position: SV_POSITION;
};

VSOut main(uint vertex_index: SV_VertexID) {
	VertexIn v = vk::RawBufferLoad<VertexIn>(push_constants.buffer_address + 
		(vertex_index * sizeof(Vertex)));
	VSOut output;
	return output;
}
