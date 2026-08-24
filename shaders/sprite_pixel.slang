struct VertexOutput {
    float2 uv;
    float4 sv_position : SV_Position;
};

struct Vertex {
    float3 position;
};

struct EntityData {
    float2 position;
    float2 scale;
    uint32_t rotation;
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

static Vertex[3][4] vertices = {
    {{1.5, 0.5, 1.0}, {-0.5, 0.5, 1.0}, {-0.5, -1.5, 1.0}},
    {{0.5, -1.5, 1.0}, {0.5, 0.5, 1.0}, {-1.5, 0.5, 1.0}},
    {{-1.5, -0.5, 1.0}, {0.5, -0.5, 1.0}, {0.5, 1.5, 1.0}},
    {{-0.5, 1.5, 1.0}, {-0.5, -0.5, 1.0}, {1.5, -0.5, 1.0}}
};

static float2[] uvs = {float2(2.0, 0.0), float2(0.0, 0.0), float2(0.0, 2.0)};

[[vk::push_constant]]
ConstantBuffer<PushConstantsVert> pushv;

[shader("vertex")]
VertexOutput vert_main(uint vid : SV_VulkanVertexID, uint iid: SV_VulkanInstanceID) {
    VertexOutput output;
    EntityData entity = pushv.entity_data[iid];
    Vertex vertex = vertices[entity.rotation][vid];
    float2 sprite_dims = pushv.sprite_dims / pushv.scene_data.screen_dims;
    // * 2.0 to make up for the / 2.0 when converting to screen space
    float sprite_scale = pushv.scene_data.sprite_scale * 2.0;
    vertex.position.xy *= pushv.scene_data.resolution_scale * sprite_dims * sprite_scale * entity.scale;
    output.sv_position = mul(pushv.scene_data.camera_view, float4(vertex.position, 1.0) + float4(entity.position, 1.0, 0.0));
    output.sv_position.zw = 1.0;
    output.uv = uvs[vid];
    return output;
}

[[vk::binding(0, 0)]]
SamplerState[] samplers;
[[vk::binding(1, 0)]]
Texture2D[] textures;

[[vk::binding(0, 1)]]
SubpassInput[] colour_attachments;
[[vk::binding(1, 1)]]
SubpassInput[] depth_attachments;


[[vk::push_constant]]
ConstantBuffer<PushConstantsFrag> pushf;

[shader("fragment")]
float4 frag_main(VertexOutput in_vert) : SV_Target
{
    SamplerState sampler = samplers[NonUniformResourceIndex(0)];
    Texture2D texture = textures[NonUniformResourceIndex(pushf.texture_idx)];
    float4 tex_sample = texture.Sample(sampler, in_vert.uv);
    if (tex_sample.a < 0.1) {
        discard;
    }
    return tex_sample;
}


