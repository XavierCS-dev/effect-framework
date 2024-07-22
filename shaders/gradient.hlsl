#pragma shader_stage(compute)
[[spv::format_rgba16f]]
RWTexture2D<float4> image : register(u0, space0);

[numthreads(16,16,1)]
void main(uint3 dt_id : SV_DispatchThreadID, uint3 gt_id : SV_GroupThreadID)
{
    int2 texelCoord = int2(dt_id.xy);
	int2 size;
	image.GetDimensions(size.x, size.y);

    if(texelCoord.x < size.x && texelCoord.y < size.y)
    {
        float4 color = float4(0.0, 0.0, 0.0, 1.0);
        if(gt_id.x != 0 && gt_id.y != 0)
        {
            color.x = (float)(texelCoord.x)/(size.x);
            color.y = (float)(texelCoord.y)/(size.y);
        }
        image[texelCoord] = color;
    }
}
