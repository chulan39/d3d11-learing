cbuffer LightCBuf
{
    float3 lightPos;//允许每帧改变灯光位置
    float3 ambient; //环境光颜色	模拟全局光照的最低亮度
    float3 diffuseColor; //灯光颜色	灯光的颜色分量
    float diffuseIntensity; //灯光强度	控制灯光亮度
    float attConst; //表示光源的基础强度，不随距离变化。它控制光在近距离的亮度
    float attLin; //表示光强度随距离线性衰减的部分，它决定中距离的亮度变化
    float attQuad; //表示光强度随距离平方衰减的部分，它影响远距离的亮度
};

cbuffer ObjectCBuf
{
    float specularIntensity;//高光密度
    float specularPower;//高光功率
    float padding[2]; //物体本身的颜色	决定反射光的基色,目前由贴图决定
};

Texture2D tex;

SamplerState splr;

float4 main(float3 viewPos : Position, float3 viewNormal : Normal, float2 tc : Texcoord) : SV_Target
{
    // renormalize interpolated normal
    viewNormal = normalize(viewNormal);//法线重归一化，如果没有重归一化会导致法线插值出现未归一化导致的线性插值问题
	// fragment to light vector data
    const float3 vToL = lightPos - viewPos; //从片元到光源的向量
    const float distToL = length(vToL); //光源距离
    const float3 dirToL = vToL / distToL; //单位化的光线方向（归一化向量）
	// diffuse attenuation
    const float att = 1.0f/(attConst + attLin * distToL + attQuad * (distToL * distToL)); //光照强度随距离衰减
	// diffuse intensity
    const float3 diffuse = diffuseColor * diffuseIntensity * att * max(0.0f, dot(dirToL, viewNormal)); //计算漫反射分量
    //reflected light vector
    const float3 w = viewNormal * dot(vToL, viewNormal);
    const float3 r = w * 2.0f - vToL;
    //calculate specular intensity based on angle between viewing vector
    const float3 specular = att * (diffuseColor * diffuseIntensity) * specularIntensity * pow(max(0.0f, dot(normalize(-r), normalize(viewPos))), specularPower);
	// final color
    return float4(saturate((diffuse + ambient) * tex.Sample(splr, tc).rgb + specular), 1.0f); //输出漫反射 + 环境光
}