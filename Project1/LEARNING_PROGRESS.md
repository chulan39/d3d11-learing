# DX11 学习进度

Work 与 Codex 共用此文件。开始前先读同目录的 [AGENTS.md](AGENTS.md)。以下记录区分学习者自述、源码现状和实际验证结果。

## 当前进度

| 项目 | 记录 |
| --- | --- |
| 最近更新 | 2026-12-30 |
| 学习方式 | 学习者亲自编写和修改代码，结合源码复盘引擎架构 |
| 课程位置 | 学习者已完成 Chili 课程，计划在系统复盘后改进操控并实现 PBR |
| 上次学习停点 | 相机操控，已讲解中键按下时保存临时环绕中心与 F 键平滑聚焦的实现步骤 |
| 待排查问题 | 八个相关 PS 字节码均含九次 Cubemap 比较采样，锯齿与跨面接缝待运行验证；旧路径的 ShadowDepth usage 转发仍遗漏 |
| 下一步 | 学习者实现动态环绕和 F 键聚焦，验证首次拖动、角度跨界及切换相机，再追踪 Camera::Translate、GetMatrix 与 Projection |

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
| 2026-12-22 | 569e8c9 后的未提交改动 | 已讲解静态与动态阴影实现拆分、固定 3×3 比较采样和 Pass 自持资源；现有 Phong_PS.cso 含 9 条比较采样指令 | 验证固定配置画面 |
| 2026-12-23 | f1eec52 后新增 SkyboxPass、CubeTexture、Skybox VS/PS | 已讲解六面纹理、相机旋转与方向坐标、远平面深度测试以及 Pass 连接；静态核对六张图片尺寸 | 验证天空盒画面、朝向及接缝 |
| 2026-12-24 | SkyboxPass.h 球体/立方体切换 | 已确认遗漏 VS 的 AddBind；反汇编 Skybox VS/PS 的 Position 和 64 字节常量匹配，Solid_VS 的输出及 192 字节常量与报错相符 | 补回绑定并运行验证 |
| 2026-12-24 | 用户贴出的 DepthCubeTexture | 已讲解六面共享纹理储存、单面 DSV 与整个 Cube SRV、ComPtr/unique_ptr 生命周期、点光源六方向渲染；本地尚无使用现有纹理及 face 的 OutputOnlyDepthStencil 构造函数 | 待保存新实现后核对 |
| 2026-12-24 | 六面点光源阴影代码排查 | 六个单面 DSV 已接入；已定位旧阴影矩阵、视口尺寸、面投影及 SRV 解绑等问题，未编译运行 | 学习者逐项修正并验证 |
| 2026-12-24 | OMSetRenderTargets 与 PS t3 冲突 | 截图确认绑定单面 DSV 时整个 Cube SRV 仍绑定在 PS t3；源码核对 DepthCubeTexture 尚无 Unbind，C2102 对应调用已拆分 | 学习者在阴影 Pass 开头解绑 SRV 后验证 |
| 2026-12-24 | DepthCubeTexture::Unbind | 已确认 Bind 和 Unbind 使用同一个 PS 槽位，解绑发生在清理深度与绑定 DSV 之前 | 重新生成并运行至少两帧 |
| 2026-12-24 | Surface::Save 导出阴影图失败 | 源码确认写入相对路径 Dumps\\shadow_0.png 前未创建父目录，项目目录当前缺少 Dumps；运行时工作目录和 WIC HRESULT 待核实 | 在运行工作目录创建 Dumps 后重新导出 |
| 2026-12-24 | shadow_1、2、5 的局部白区 | 已核对 PNG 白色占比约 12.8%、12.0%、10.7%；2 面符合天井开口，1、5 面地面按默认灯位和模型顶点复算存在越界深度 | 对照原始深度与逐像素写入结果 |
| 2026-12-24 | 原始阴影深度导出 | 六面导出已使用 false，三面白色像素数与上次相同；1 面 (500,871) 灰度 1，下一行 255；3 面中心灰度 111 | 待验证逐像素深度写入 |
| 2026-12-24 | Shadow_VS.hlsl 与 PShadow_Static.hlsli | 已讲解裁剪先于 PS、透视校正插值位置后求长度；按默认灯位和一种地面三角形拆分复算 -Y 中心距离约 43.8，实际几何距离约 5.13 | 对照逐像素深度与导出图，检查 Bias |
| 2026-12-24 | 逐像素径向深度修改步骤 | 已讲解 VS 输出位置、PS 的 SV_Depth、Pass 绑定和 HLSL 编译输出路径，待学习者修改 | 检查编译产物和六面导出图 |
| 2026-12-24 | FXC X4530 | 已核对新 VS、PS 与 Pass 绑定，FXC 在 ps_4_0_level_9_1 和 9_3 复现错误，ps_4_0、ps_5_0、vs_5_0 独立编译通过，SM 5.0 接口匹配 | 工程重建和画面待验证 |
| 2026-12-24 | DrawIndexed 着色器连接异常 | 更正上轮接口匹配判断，SM 5.0 独立编译通过但 VS 输出 Position 在 o1，PS 从 v0 读取；已核对项目 ShaderBins 及天空盒对照 | 调整字段顺序后待验证 |
| 2026-12-24 | 点光源阴影摩尔纹 | 学习者确认贴图恢复后出现条纹并回退；已核对当前 NullPixelShader 和无偏差的比较值，讲解采样端偏差与普通投影深度替代方案 | 验证自阴影判断 |
| 2026-12-27 | hw3d.args.json、process.json、ScriptCommander.cpp | 已讲解 --commands 参数、nlohmann::json 解析、按序分派及 Completion 退出，静态核对 run-tests 会写入 test.npy | 追踪具体命令参数 |
| 2026-12-27 | PowerShell 启动命令 | 已核对 Project1.exe、process.json 和测试模型位于项目工作目录，已讲解 --commands 调用方式 | 学习者可自行运行并检查完成弹窗和 test.npy |
| 2026-12-27 | Testing.cpp 的 TestNumpy | 已用 PowerShell 读取实际 test.npy，核对 3×2 的 int32 数组和按行排列的六个值 | 可继续学习 NPY 格式 |
| 2026-12-27 | VS Code 中读取 test.npy | 已讲解用 Python 标准库 struct 读取当前文件及通过选定的解释器安装 NumPy，Python 运行待验证 | 对照 TestNumpy 写入值 |
| 2026-12-27 | uv 虚拟环境与 VS Code | 已用 .local/.venv 的 Python 和 NumPy 2.5.5 读取 test.npy，数组与 C++ 写入一致；外部 Python 脚本第 3 行路径缺少引号 | 学习者选择解释器并修正路径后验证 |
| 2026-12-27 | Python 3.15 与 NumPy | 已用独立安装的 Python 运行修正后的脚本，输出 3×2 int32 数组，与 TestNumpy 一致 | VS Code 可选择 Python315 解释器 |
| 2026-12-28 | 5ce1ee4 与 RenderTarget 未提交改动 | 已讲解 DSV 负责遮挡、RTV 保存距离、SRV 采样及 Staging 读回；反汇编确认 Position 寄存器匹配和 SV_TARGET 输出 | 验证空白区域与单面读回 |
| 2026-12-28 | ShadowMappingPass 与 RenderTarget 新改动 | 已讲解 dumpFlag、单面读回和 NPY 形状、投影斜率偏差及光照衰减；已核对 VS/PS 字节码签名，尚无新阴影 NPY | 检查导出与实际画面 |
| 2026-12-28 | eea9471 后的未提交改动 | 已讲解六面 DSV、NullPixelShader、主轴投影深度、硬件偏差及 PNG 灰度转换；已核对现有 VS 和 Phong_PS 字节码 | 验证阴影和导出画面 |
| 2026-12-28 | PShadow_Static.hlsli 阴影锯齿 | 已对照 f1eec52 的 3×3 PCF 与现有八个 PS 字节码，讲解 Cubemap 面内方向偏移与固定比较深度 | 学习者实现并验证多点采样 |
| 2026-12-28 | Cubemap PCF 采样推导 | 已讲解 +Z 面数值示例、九次比较的双线性覆盖范围及固定主轴深度 | 学习者重编译相关 PS 并在固定视角对比边缘及接缝 |
| 2026-12-28 | PShadow_Static.hlsli 逐行检查 | 已核对 t3、s1、贴图尺寸与投影参数，FXC 反汇编确认八个 PS 均展开九次采样，Phong_PS 重复计算 major | 固定视角验证阴影边缘与跨面接缝，按需简化深度函数 |
| 2026-12-29 | 引擎复盘第 1 讲 | 已静态追踪 wWinMain → App::Go → DoFrame → RenderGraph → Job → DrawIndexed → Present，讲解所有权、通道位掩码与资源依赖 | 第 2 讲窗口、输入、计时和相机控制 |
| 2026-12-29 | 第 1 讲自测第 2、3 题 | 学习者独立答对任务累积和 A、B 相机控制对象，已讲解重复绘制开销、Job 借用指针及光标条件 | 第 2 讲窗口与输入 |
| 2026-12-29 | 引擎复盘第 2 讲 | 已静态追踪 Window 回调、Keyboard 位集与队列、Mouse 原始位移、ImGui 捕获和 ChiliTimer；已指出鼠标分支使用键盘捕获标志，实际交互待验证 | 第 3 讲相机与操控 |
| 2026-12-29 | 中键环绕相机 | 已讲解 ImGui 帧输入、相机 A 测试中心、Sponza 包围盒中心以及绕点旋转的半径约束 | 学习者实现并验证拖动、UI 捕获与灯光相机保护 |
| 2026-12-30 | Alt 切换后视角跳变 | 已静态定位 Camera::Orbit 重算朝向及 App::Handle 零阈值触发条件，已讲解动态中心与固定中心的取舍 | 断点核对鼠标位移和角度，运行效果待验证 |
| 2026-12-30 | UE5 编辑器视口对照 | 已讲解自由飞行、环绕与显式聚焦的区别，以及保留当前朝向时如何选环绕中心 | 验证中键首次拖动的连续性 |
| 2026-12-30 | 环绕与聚焦实现步骤 | 已讲解复用相机朝向、按下中键记录中心、F 键按最短角度插值与输入取消条件 | 学习者修改后检查代码并验证交互 |
