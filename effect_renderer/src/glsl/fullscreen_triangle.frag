#version 450

layout (input_attachment_index = 0, binding = 0) uniform subpassInput input_colour;

layout (location = 0) in vec2 in_uv;

layout(location = 0) out vec4 out_colour;

void main() {
    out_colour = subpassLoad(input_colour); 
}
