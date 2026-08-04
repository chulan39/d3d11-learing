struct VSout
{
    float4 color : Color;
    float4 pos : SV_POSITION;
};

VSout main( float2 pos : POSITION,float4 color:Color )
{
    VSout vso;
    vso.pos = float4(pos.x, pos.y, 0.0f, 1.0f);
    vso.color = color;
    return vso;
}