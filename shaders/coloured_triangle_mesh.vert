#version 450
#extension GL_EXT_buffer_reference : require

layout (location = 0) out vec3 out_colour;
layout (location = 1) out vec2 out_uv;

struct Vertex {

	vec3 position;
	vec3 normal;
	vec4 colour;
	float uv_x;
	float uv_y;
}; 

layout(buffer_reference, std430) readonly buffer VertexBuffer{ 
	Vertex vertices[];
};

//push constants block
layout( push_constant ) uniform constants
{	
	mat4 render_matrix;
	VertexBuffer vertex_buffer;
} PushConstants;

void main() 
{	
	//load vertex data from device adress
	Vertex v = PushConstants.vertex_buffer.vertices[gl_VertexIndex];

	//output data
	gl_Position = PushConstants.render_matrix * vec4(v.position, 1.0f);
	out_colour = v.colour.xyz;
	out_uv.x = v.uv_x;
	out_uv.y = v.uv_y;
}
