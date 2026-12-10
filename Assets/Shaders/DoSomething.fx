// Position-only vertices in clip space, painted in one flat amber color.

struct VSInput
{
    float3 position : POSITION;
};

struct VSOutput
{
    float4 position : SV_Position;
};

VSOutput VS(VSInput input)
{
    VSOutput output;
    output.position = float4(input.position, 1.0f);
    return output;
}

float4 PS(VSOutput input) : SV_Target
{
    return float4(1.0f, 0.78f, 0.05f, 1.0f);
}
