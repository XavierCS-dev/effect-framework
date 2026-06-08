// TODO: Not yet supported

// We need:
// Vertex Shader:
// In:
// - UVs or calculate vertices in shader based on sprite res
// - sprite transform
// - camera projection
// - camera view
// - vulkan Instance index
// - vulkan vertex index
// - buffer addresses for instance data, and also UVs if needed
// Out:
// - Vertices either set or calculated in shader
// - UVs - either 0-1 set or calculated in cpp
// Do:
// - If needed calculate vertices
// - calculate coordinates based on sprite vertices and transform, and camera projection and view
// 
// Fragment Shader:
// In:
// - Vertex Position
// - Vertex UV
// - texture index
// - sampler index (if using multiple samplers?)
// Out:
// - Fragment colour
// Do:
// - Sample correct texture using correct sampler and return the colour
//
// General:
// define structs eg vertex and scene data (buffer) and push constants with offsets
// push constants first need to be defined in cpp


struct Vertex {
  float4 position;
};

struct VertexOut {
  float4 position;
  float2 uv;
};

struct Transform {
  float4x4 transform;
};

struct UV {
  float2[4] uv;
};

struct SceneData {
  float4x4 projection;
  float4x4 view;
};

struct PushConstants {
  Transform* entity_data;
  SceneData* scene_data;
  UV* uv_data;
  uint texture_index;
};


[[vk::push_constant]]
ConstantBuffer<PushConstants> p_constants;


static Vertex[] vertices = {{0.5, 0.5, 1.0, 1.0}, {-0.5, 0.5, 1.0, 1.0}, {-0.5, -0.5, 1.0, 1.0}, {0.5, -0.5, 1.0, 1.0}};


[shader("vertex")]
VertexOut vertMain(uint vid : SV_VulkanVertexID, uint iid: SV_VulkanInstanceID) {
    VertexOut out_vertex;
    out_vertex.position = mul(p_constants.scene_data.projection, mul(p_constants.scene_data.view, mul(p_constants.entity_data[iid].transform, vertices[vid].position)));
    out_vertex.uv = p_constants.uv_data[iid].uv[vid];
    return out_vertex;
}



[[vk::binding(0, 0)]]
SamplerState sampler;
[[vk::binding(1, 0)]]
Texture2D[] textures;

[shader("fragment")]
float4 fragMain(VertexOut vin) {
  return textures[p_constants.texture_index].Sample(sampler, vin.uv);
}
