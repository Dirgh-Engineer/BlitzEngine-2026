cbuffer TransformBuffer : register(b0)
{
    float4x4 worldViewProjection;
};
struct VS_INPUT
{
    float3 position : POSITION;
    float4 color : COLOR;
};
struct VS_OUTPUT
{
    float4 position : SV_POSITION;
    float4 color : COLOR;
};
VS_OUTPUT VS(VS_INPUT input)
{
    VS_OUTPUT output;
    output.position = mul(float4(input.position, 1.0f), worldViewProjection);
    output.color = input.color;
    return output;
}
float4 PS(VS_OUTPUT input) : SV_Target
{
    return input.color;
}
