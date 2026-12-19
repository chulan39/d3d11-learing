# AI 辅助学习文件
为定位像素着色器编译错误，使用 FXC 对同一份源码测试两个编译目标。
测试入口为 Phong_PS.hlsl 和 ShadowTest_PS.hlsl。两者在 ps_4_0_level_9_3 均报 X3548。
生成文件为 ps_5_0.cso 和 ShadowTest_ps_5_0.cso。项目不引用这些文件。
