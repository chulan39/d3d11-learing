cbuffer LightCBuf
{
    float3 lightPos;//允许每帧改变灯光位置
};

static const float3 materialColor = { 0.7f, 0.7f, 0.9f }; //物体本身的颜色	决定反射光的基色
static const float3 ambient = { 0.05f, 0.05f, 0.05f }; //环境光颜色	模拟全局光照的最低亮度
static const float3 diffuseColor = { 1.0f, 1.0f, 1.0f }; //灯光颜色	灯光的颜色分量
static const float diffuseIntensity = 1.0f; //灯光强度	控制灯光亮度
static const float attConst = 1.0f; 
static const float attLin = 0.045f;
static const float attQuad = 0.0075f; //衰减系数	控制光随距离衰减的速度

float4 main(float3 worldPos : Position, float3 n : Normal) : SV_Target
{
	// fragment to light vector data
    const float3 vToL = lightPos - worldPos; //从片元到光源的向量
    const float distToL = length(vToL); //光源距离
    const float3 dirToL = vToL / distToL; //单位化的光线方向（归一化向量）
	// diffuse attenuation
    const float att = 1.0f/(attConst + attLin * distToL + attQuad * (distToL * distToL)); //光照强度随距离衰减
	// diffuse intensity
    const float3 diffuse = diffuseColor * diffuseIntensity * att * max(0.0f, dot(dirToL, n)); //计算漫反射分量
	// final color
    return float4(saturate(diffuse + ambient), 1.0f); //输出漫反射 + 环境光
}