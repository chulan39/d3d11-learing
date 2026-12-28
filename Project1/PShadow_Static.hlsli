TextureCube smap : register(t3);
SamplerComparisonState ssam : register(s1);

static const float zf = 100.0f;
static const float zn = 0.5f;
static const float c1 = zf / (zf - zn);
static const float c0 = -zn * zf / (zf - zn);

float Shadow(const in float4 shadowPos)
{
    const float3 d = shadowPos.xyz;
    const float3 m = abs(d);
    const float major = max(m.x, max(m.y, m.z));

    if (major < zn || major > zf)
    {
        return 1.0f;
    }

    const float compareDepth = (c1 * major + c0) / major;;

    uint width, height;
    smap.GetDimensions(width, height);
    const float stepSize = 2.0f * major / float(width);
    
    float3 axisU;
    float3 axisV;

    if (m.x >= m.y && m.x >= m.z)
    {
        axisU = float3(0, 1, 0);
        axisV = float3(0, 0, 1);
    }
    else if (m.y >= m.z)
    {
        axisU = float3(1, 0, 0);
        axisV = float3(0, 0, 1);
    }
    else
    {
        axisU = float3(1, 0, 0);
        axisV = float3(0, 1, 0);
    }
    
    float visibility = 0.0f;

[unroll]
    for (int y = -1; y <= 1; ++y)
    {
    [unroll]
        for (int x = -1; x <= 1; ++x)
        {
            float3 dir = d + stepSize * (x * axisU + y * axisV);
            visibility += smap.SampleCmpLevelZero(ssam, dir, compareDepth);
        }
    }

    return visibility / 9.0f;
}