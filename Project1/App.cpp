//窗口实际运行
#include "App.h"
#include <memory>
#include <algorithm>
#include "ChiliMath.h"
#include "Surface.h"
#include "GDIPlusManager.h"
#include "imgui/imgui.h"


namespace dx = DirectX;

GDIPlusManager gdipm;

App::App()
	:
	wnd(1280, 720, L"The Donkey Fart Box"),
	light(wnd.Gfx())
{
	wnd.Gfx().SetProjection(dx::XMMatrixPerspectiveLH(1.0f, 9.0f / 16.0f, 0.5f, 40.0f));
}

void App::DoFrame()
{
	const auto dt = timer.Mark()*speed_factor;
	//空格切换是否启用imgui
	
	wnd.Gfx().BeginFrame(0.07f, 0.0f, 0.12f);//背景色
	wnd.Gfx().SetCamera(cam.GetMatrix());//获取相机矩阵
	//绑定灯光
	light.Bind(wnd.Gfx(), cam.GetMatrix());

	nano.Draw(wnd.Gfx());

	light.Draw(wnd.Gfx());

	cam.SpawnControlWindow();
	light.SpawnControlWindow();
	ShowImguiDemoWindow();
	nano.ShowWindow();

	//present
	wnd.Gfx().EndFrame();
}

void App::ShowImguiDemoWindow()//模型控制
{
	static bool show_demo_window = true;
	if (show_demo_window)
	{
		ImGui::ShowDemoWindow(&show_demo_window);
	}
}

App::~App()
{}

int App::Go()
{
	while (true)//一直运行，直到收到quit消息
	{
		if (const auto ecode = Window::ProcessMessage())//检测是否退出
		{
			return *ecode;
		}

		DoFrame();
	}
}