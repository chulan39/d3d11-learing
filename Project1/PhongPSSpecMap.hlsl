cbuffer LightCBuf
{
    float3 lightPos; //允许每帧改变灯光位置
    float3 ambient; //环境光颜色	模拟全局光照的最低亮度
    float3 diffuseColor; //灯光颜色	灯光的颜色分量
    float diffuseIntensity; //灯光强度	控制灯光亮度
    float attConst; //表示光源的基础强度，不随距离变化。它控制光在近距离的亮度
    float attLin; //表示光强度随距离线性衰减的部分，它决定中距离的亮度变化
    float attQuad; //表示光强度随距离平方衰减的部分，它影响远距离的亮度
};

Texture2D tex;
Texture2D spec;

SamplerState splr;

static const float specularPowerFactor = 100.0f;

float4 main(float3 worldPos : Position, float3 n : Normal, float2 tc : Texcoord) : SV_Target
{
	// fragment to light vector data
    const float3 vToL = lightPos - worldPos;
    const float distToL = length(vToL);
    const float3 dirToL = vToL / distToL;
	// attenuation
    const float att = 1.0f / (attConst + attLin * distToL + attQuad * (distToL * distToL));
	// diffuse intensity
    const float3 diffuse = diffuseColor * diffuseIntensity * att * max(0.0f, dot(dirToL, n));
	// reflected light vector
    const float3 w = n * dot(vToL, n);
    const float3 r = w * 2.0f - vToL;
	// calculate specular intensity based on angle between viewing vector and reflection vector, narrow with power function
    const float4 specularSample = spec.Sample(splr, tc);
    const float3 specularReflectionColor = specularSample.rgb;//强度，rgb通道
    const float specularPower = specularSample.a * specularPowerFactor; //a通道范围为0到1，需要乘上一个数字来转换成实际功率
    const float3 specular = att * (diffuseColor * diffuseIntensity) * pow(max(0.0f, dot(normalize(-r), normalize(worldPos))), specularPower);
	// final color
    return float4(saturate((diffuse + ambient) * tex.Sample(splr, tc).rgb + specular * specularReflectionColor), 1.0f);
}