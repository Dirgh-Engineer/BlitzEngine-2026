// 3D shader that paints each pixel with a color looked up from a texture.

cbuffer TransformBuffer : register(b0)
{
    row_major float4x4 wvp;
};

Texture2D diffuseMap : register(t0);
SamplerState diffuseSampler : register(s0);

struct VSInput
{
    float3 position : POSITION;
    float2 uv       : TEXCOORD;
};

struct VSOutput
{
    float4 position : SV_Position;
    float2 uv       : TEXCOORD;
};

VSOutput VS(VSInput input)
{
    VSOutput output;
    output.position = mul(float4(input.position, 1.0f), wvp);
    output.uv = input.uv;
    return output;
}

float4 PS(VSOutput input) : SV_Target
{
    return diffuseMap.Sample(diffuseSampler, input.uv);
}
