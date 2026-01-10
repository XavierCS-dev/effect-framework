#version 450

layout (location = 0) out vec2 out_uv;


void main() {
    // May be better to replace with hard coded coordinates
    // Credit Sascha willems
    /* Out UV
    if gl_VertexIndex == 0:
        x == 0, y == 0
    if gl_VertexIndex == 1:
        x == 2
        y == 0
    if gl_VertexIndex == 2:
        x == 0
        y == 2
    */

    /* gl_Position:
    if gl_VertexIndex == 0:
        x == -1, y == -1
    if gl_VertexIndex == 1:
        x == 3, y == -1
    if gl_VertexIndex == 2:
        x == -1, y == 3
    */
    out_uv = vec2((gl_VertexIndex << 1) & 2, gl_VertexIndex & 2);
    gl_Position = vec4(out_uv * 2.0f + -1.0f, 0.0f, 1.0f);
}
