cbuffer PointLightCBuf : register(b0)//指定寄存器防止编译顺序出错
{
    float3 viewLightPos;
    float3 ambient;
    float3 diffuseColor;
    float diffuseIntensity;
    float attConst;
    float attLin;
    float attQuad;
};