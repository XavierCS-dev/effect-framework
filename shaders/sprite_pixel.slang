struct VertexOutput {
    float2 uv;
    float4 sv_position : SV_Position;
};

struct Vertex {
    float3 position;
};

struct EntityData {
    float4x4 transformation;
};

struct PixelSceneData {
    // No projection needed
    float4x4 camera_view;
    float2 screen_dims;
    float resolution_scale;
    float sprite_scale;
};

struct PushConstantsVert {
    EntityData* entity_data;
    PixelSceneData* scene_data;
    float2 sprite_dims;
};

struct PushConstantsFrag {
    [[vk::offset(24)]]
    uint32_t texture_idx;
};

static Vertex[] vertices = {{1.0, 1.0, 1.0}, {0.0, 1.0, 1.0}, {0.0, 0.0, 1.0}, {1.0, 0.0, 1.0}};
static float2[] uvs = {float2(1.0, 0.0), float2(0.0, 0.0), float2(0.0, 1.0), float2(1.0, 1.0)};

[[vk::push_constant]]
ConstantBuffer<PushConstantsVert> pushv;

[shader("vertex")]
VertexOutput vertMain(uint vid : SV_VulkanVertexID, uint iid: SV_VulkanInstanceID) {
    VertexOutput output;
    Vertex vertex = vertices[vid];
    vertex.position.xy *= pushv.scene_data.resolution_scale * pushv.sprite_dims * pushv.scene_data.sprite_scale;
    EntityData entity = pushv.entity_data[iid];
    output.sv_position = mul(pushv.scene_data.camera_view, mul(entity.transformation, float4(vertex.position, 1.0)))
            * pushv.scene_data.resolution_scale;
    // Snap to pixel boundary and add 0.5 to get to pixel centre, so the correct colour is sampled
    output.sv_position.xy = floor(output.sv_position.xy) + 0.5;
    // TODO: Remove print
    printf("floor is x: %f, y: %f z: %f, w: %f", output.sv_position.x, output.sv_position.y, output.sv_position.z, output.sv_position.w);
    output.sv_position.xy /= pushv.scene_data.screen_dims;
    output.sv_position.xy -= 1.0;
    output.sv_position.zw = 1.0;
    output.uv = uvs[vid];
    printf("output is x: %f, y: %f z: %f, w: %f", output.sv_position.x, output.sv_position.y, output.sv_position.z, output.sv_position.w);
    return output;
}

[[vk::binding(0, 0)]]
SamplerState sampler;
[[vk::binding(1, 0)]]
Texture2D[] textures;

[[vk::push_constant]]
ConstantBuffer<PushConstantsFrag> pushf;

[shader("fragment")]
float4 fragMain(VertexOutput in_vert) : SV_Target
{
    Texture2D texture = textures[NonUniformResourceIndex(pushf.texture_idx)];
    float4 tex = texture.Sample(sampler, in_vert.uv);
    return tex;
}


