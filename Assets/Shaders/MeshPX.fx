cbuffer TransformBuffer : register(b0)
{
    float4x4 worldViewProjection;
    float4 effects;
    float4x4 worldView;
    float4 viewport;
};

Texture2D surfaceTexture : register(t0);
SamplerState surfaceSampler : register(s0);

// Material IDs match TextureShape in MeshBuilderState.cpp.
static const int Brick = 0;
static const int Tile = 1;
static const int Basketball = 2;
static const int Sky = 3;
static const int Sandstone = 4;
static const int Steel = 5;
static const int Timber = 6;
static const int Donut = 7;
static const int Crystal = 8;
static const int Backdrop = 9;

struct VSInput
{
    float3 position : POSITION;
    float2 uv : TEXCOORD0;
};

struct VSOutput
{
    float4 position : SV_POSITION;
    float2 uv : TEXCOORD0;
    float3 localPosition : TEXCOORD1;
    float3 viewPosition : TEXCOORD2;
};

VSOutput VS(VSInput input)
{
    VSOutput output;
    output.position = mul(float4(input.position, 1.0f), worldViewProjection);
    output.uv = input.uv;
    output.localPosition = input.position;
    output.viewPosition = mul(float4(input.position, 1.0f), worldView).xyz;
    return output;
}

// Soft studio backdrop, in screen space so it stays put while the object turns.
float3 StudioBackground(float2 pixel)
{
    float2 p = pixel / viewport.xy;
    float2 fromLight = (p - float2(0.43f, 0.41f)) * float2(1.3f, 1.0f);
    float pool = exp(-7.0f * dot(fromLight, fromLight));
    float3 dark = float3(0.025f, 0.037f, 0.063f);
    float3 light = float3(0.060f, 0.100f, 0.155f);
    return lerp(dark, light, pool);
}

float Height(float2 uv, int kind)
{
    if (kind == Brick)
    {
        float row = floor(uv.y * 4.0f);
        float2 brick = frac(float2(uv.x * 4.0f + 0.5f * fmod(row, 2.0f), uv.y * 4.0f));
        float2 edge = min(brick, 1.0f - brick);
        return smoothstep(0.015f, 0.065f, min(edge.x, edge.y));
    }
    if (kind == Tile)
    {
        float2 tile = frac(uv * 8.0f);
        float2 edge = min(tile, 1.0f - tile);
        return smoothstep(0.018f, 0.105f, min(edge.x, edge.y));
    }
    if (kind == Timber)
    {
        float edge = min(min(uv.x, uv.y), min(1.0f - uv.x, 1.0f - uv.y));
        float face = 1.0f - smoothstep(0.125f, 0.15f, edge);
        return face + 0.22f * smoothstep(0.02f, 0.07f, frac(uv.y * 5.0f));
    }
    if (kind == Sandstone)
    {
        float course = uv.y * 10.0f;
        float brick = frac(uv.x * 9.0f + 0.5f * fmod(floor(course), 2.0f));
        return uv.y < 0.26f ? 0.8f : smoothstep(0.022f, 0.075f, min(frac(course), brick));
    }
    return 0.0f;
}

float4 PS(VSOutput input) : SV_Target
{
    const int kind = (int)effects.w;
    if (kind == Backdrop)
        return float4(StudioBackground(input.position.xy), 1.0f);

    const float3 texel = surfaceTexture.Sample(surfaceSampler, input.uv).rgb;
    if (kind == Sky)
        return float4(texel, 1.0f);

    const float3 toEye = normalize(-input.viewPosition);
    const float3 dpdx = ddx(input.viewPosition);
    const float3 dpdy = ddy(input.viewPosition);
    float3 normal = normalize(cross(dpdx, dpdy));
    normal *= dot(normal, toEye) < 0.0f ? -1.0f : 1.0f;
    if (kind == Basketball || kind == Donut)
    {
        // Radial normals keep the basketball smooth across triangles and its UV seam.
        float3 localNormal = input.localPosition;
        if (kind == Donut)
        {
            // Subtract the torus centerline to recover the tube's radial normal.
            float2 center = normalize(localNormal.xz) * 0.93f;
            localNormal.xz -= center;
        }
        normal = normalize(mul(normalize(localNormal), (float3x3)worldView));
    }
    else if (kind == Brick || kind == Tile || kind == Timber || kind == Sandstone)
    {
        const float h = Height(input.uv, kind);
        const float3 r1 = cross(dpdy, normal);
        const float3 r2 = cross(normal, dpdx);
        const float det = dot(dpdx, r1);
        const float3 gradient = (ddx(h) * r1 + ddy(h) * r2) * sign(det);
        const float depth = kind == Brick || kind == Timber ? 0.021f : 0.010f;
        normal = normalize(max(abs(det), 1e-8f) * normal - depth * gradient);
    }

    const float3 key = normalize(float3(-0.58f, 0.82f, -0.55f));
    const float3 fill = normalize(float3(0.85f, 0.06f, -0.48f));
    const float3 rim = normalize(float3(0.55f, 0.35f, 0.72f));
    const float diffuse = saturate(dot(normal, key));
    const float softenedRim = pow(1.0f - saturate(dot(normal, toEye)), 3.0f)
        * saturate(0.4f + dot(normal, rim));
    const bool isGold = kind == Sandstone && input.uv.y < 0.26f;
    const bool isIcing = kind == Donut && input.uv.y > 0.10f && input.uv.y < 0.40f;
    float gloss = 0.045f;
    float sharpness = 34.0f;
    if (kind == Tile || isIcing)
        gloss = 0.19f;
    if (kind == Steel || kind == Crystal || isGold)
    {
        gloss = 0.34f;
        sharpness = kind == Steel ? 17.0f : 52.0f;
    }
    const float specular = gloss * pow(saturate(dot(normal, normalize(key + toEye))), sharpness);
    const float3 albedo = pow(texel, 2.2f);
    const float3 lighting = float3(0.20f, 0.24f, 0.34f)
        + diffuse * float3(1.24f, 1.13f, 1.03f)
        + saturate(dot(normal, fill)) * float3(0.16f, 0.23f, 0.34f);
    const float3 lightTint = isGold ? float3(1.0f, 0.68f, 0.23f) : float3(1.0f, 0.90f, 0.78f);
    const float3 linearColor = albedo * lighting
        + specular * lightTint
        + softenedRim * float3(0.032f, 0.065f, 0.12f)
        + (kind == Crystal ? albedo * 0.13f : 0.0f);
    return float4(pow(saturate(linearColor), 1.0f / 2.2f), 1.0f);
}
