// Neon Cyberpunk HelloCube - shader model 5.0, entry points VS and PS.
cbuffer TransformBuffer : register(b0)
{
    float4x4 worldViewProjection;
    float4 effects; // time, neon edge width, glow intensity, reserved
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
    float3 localPos : TEXCOORD0;
};

VS_OUTPUT VS(VS_INPUT input)
{
    VS_OUTPUT output;
    output.position = mul(float4(input.position, 1.0f), worldViewProjection);
    output.color = input.color;
    output.localPos = input.position;
    return output;
}

float4 PS(VS_OUTPUT input) : SV_Target
{
    float3 p = abs(input.localPos);
    // Each fragment is on one of x/y/z = +/- 1 faces; the other coordinates
    // approach +/- 1 near the edges of that face.
    float3 isFace = float3(
        step(p.y, p.x) * step(p.z, p.x),
        step(p.x, p.y) * step(p.z, p.y),
        step(p.x, p.z) * step(p.y, p.z));
    float3 tangent = p * (1.0f - isFace);
    float edgeDistance = 1.0f - max(tangent.x, max(tangent.y, tangent.z));
    float edge = 1.0f - smoothstep(effects.y * 0.25f, effects.y, edgeDistance);
    float pulse = 0.77f + 0.23f * sin(effects.x * 2.9f);
    float shimmer = 0.03f + 0.02f * sin(effects.x * 1.4f
        + input.localPos.x * 7.0f + input.localPos.y * 4.0f);
    float3 darkFace = input.color.rgb * (0.16f + shimmer);
    float3 neon = input.color.rgb * (1.4f + 0.95f * pulse) * effects.z;
    float3 finalColor = lerp(darkFace, neon, edge);
    // Bright in-shader edges; true bloom requires a separate post-process pass.
    return float4(saturate(finalColor), 1.0f);
}
