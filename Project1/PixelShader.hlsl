float4 main(float4 color:Color) : SV_TARGET
{
    return face_colors[tid / 2];
}