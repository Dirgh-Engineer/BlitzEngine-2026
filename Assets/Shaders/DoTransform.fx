// 3D shader: world * view * projection arrives in a constant buffer, vertex colors pass through.

cbuffer TransformBuffer : register(b0)
{
    row_major float4x4 wvp;
};

struct VSInput
{
    float3 position : POSITION;
    float4 color    : COLOR;
};

struct VSOutput
{
    float4 position : SV_Position;
    float4 color    : COLOR;
};

VSOutput VS(VSInput input)
{
    VSOutput output;
    output.position = mul(float4(input.position, 1.0f), wvp);
    output.color = input.color;
    return output;
}

float4 PS(VSOutput input) : SV_Target
{
    return input.color;
}
