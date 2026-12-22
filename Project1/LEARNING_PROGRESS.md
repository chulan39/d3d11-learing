# DX11 学习进度

Work 与 Codex 共用此文件。开始前先读同目录的 [AGENTS.md](AGENTS.md)。以下记录区分学习者自述、源码现状和实际验证结果。

## 当前进度

| 项目 | 记录 |
| --- | --- |
| 最近更新 | 2026-12-22 |
| 学习方式 | 跟随 GitHub 课程，学习者亲自编写和修改代码 |
| 课程位置 | 尚未提供课程链接、章节及视频时间点 |
| 上次学习停点 | 已讲解 ShadowRasterizer 的 Pre Bias、Slope Bias、Clamp 与 HLSL Post Bias 的区别及计算公式 |
| 待排查问题 | 当前源码及现有 Phong_PS.cso 静态核对，运行画面待验证；ShadowTest 输出路径及 ShadowDepth usage 转发仍需核对 |
| 下一步 | 对比 Shadows 窗口中的 Pre/Post Bias、Slope Bias 与 Clamp，观察倾斜表面自阴影和接触阴影 |

## 学习基础与关注点

- **C++** 了解基础语法。模板、智能指针、所有权和生命周期需要结合实际代码展开。
- **数据结构** 正在学习，树、图、哈希相关内容需要从基本概念讲起。
- **学习目标** 能解释关键代码的作用和设计原因，独立完成实现、排错与验证。

## 源码导航

以下是初次查看工程时找到的入口，仅供定位，不能据此判断课程进度或掌握程度。

| 想了解的问题 | 从哪里开始 |
| --- | --- |
| 应用使用哪种渲染图？ | `App.h` 中的 `Rgph::BlurOutlineRenderGraph rg` |
| 主相机和阴影相机在哪里绑定？ | `App.cpp` 中的 `rg.BindMainCamera(...)` 和 `rg.BindShadowCamera(...)` |
| 从哪里追踪一帧的渲染和重置？ | `App.cpp` 中的 `rg.Execute(...)` 和 `rg.Reset()` |

## 学习记录

| 日期 | 主题与代码位置 | 讲解、实践或验证结果 | 下次继续 |
| --- | --- | --- | --- |
| 2026-12-12 | 建立学习约定 | 已记录学习基础和只读边界，未评估知识掌握程度 | 从学习者的下一个问题开始 |
| 2026-12-14 | VShadow.hlsli 与 PShadow.hlsli | 已讲解保留 float4 到像素阶段再除以 w 的原因，未运行 | 追踪两个相机的 w |
| 2026-12-16 | ShadowSampler.cpp 与 PShadow.hlsli | 已讲解当前普通采样为何仍输出二值阴影，以及比较过滤和可见度混合 | 在相同视角下验证 PCF 前后的边缘 |
| 2026-12-16 | PShadow.hlsli 与 Project1.vcxproj | FXC 验证 Phong_PS 与 ShadowTest_PS 在 ps_4_0_level_9_3 报 X3548，在 ps_5_0 编译通过 | 检查实际项目编译目标并重建 |
| 2026-12-19 | 四点阴影采样与 Bias | x64 Debug/Release 已设置 SM5.0，八种相关 PS 独立编译通过；已讲解半 texel 偏移、平均可见度及邻点深度差 | 验证画面并检查输出路径和 usage 转发 |
| 2026-12-19 | 半 texel 与双线性采样范围 | 已讲解四个偏移采样点的 2×2 插值范围、合计 3×3 texel 和权重变化 | 学习者可通过移动 P 和选择 A–D 验证 |
| 2026-12-19 | PShadow.hlsli、ShadowSampler.cpp（9147424 后未提交改动） | 已讲解 SampleCmpLevelZero 先比较再插值、5×5 采样、unroll 和深度范围判断；本轮静态核对 | 验证边缘和性能变化 |
| 2026-12-21 | 29a8c5b 后的未提交修改 | 已讲解 Shadows 控制窗口到 b2/s1/s2 的数据流、四种 sampler 状态和位掩码；反汇编现有 Phong_PS.cso 确认比较与普通采样均已展开、常量布局为 0/4/8 字节 | 实际切换模式并观察阴影 |
| 2026-12-22 | ShadowRasterizer 与 ShadowMappingPass | 已讲解光栅化深度偏差公式、斜率项和 Clamp 上限，以及与 PS 比较偏差的关系；源码核对确认 ShadowDepth usage 转发仍遗漏 | 验证各偏差项对实际画面的影响 |
