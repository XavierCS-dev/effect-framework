#pragma shader_stage(fragment)

struct FSInput {
    [[vk::location(0)]] float3 colour: COLOR0;
};

struct FSOutput {
    [[vk::location(0)]] float4 colour: COLOR0;
};

FSOutput main(FSInput input)
{
	FSOutput output;
	output.colour = float4(input.colour , 1.0);
	return output;
}
