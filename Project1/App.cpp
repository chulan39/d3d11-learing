//窗口实际运行
#include "App.h"
#include <memory>
#include <algorithm>
#include "ChiliMath.h"
#include "Surface.h"
#include "GDIPlusManager.h"
#include "imgui/imgui.h"
#include "VertexBuffer.h"


namespace dx = DirectX;

GDIPlusManager gdipm;

App::App()
	:
	wnd(1280, 720, L"The Donkey Fart Box"),
	light(wnd.Gfx()),
	plane(wnd.Gfx(), 3.0f)
{
	plane.SetPos({ 1.0f,17.0f,-1.0f });
	wnd.Gfx().SetProjection(dx::XMMatrixPerspectiveLH(1.0f, 9.0f / 16.0f, 0.5f, 40.0f));
}

void App::DoFrame()
{
	const auto dt = timer.Mark()*speed_factor;
	
	wnd.Gfx().BeginFrame(0.07f, 0.0f, 0.12f);//背景色
	wnd.Gfx().SetCamera(cam.GetMatrix());//获取相机矩阵
	//绑定灯光
	light.Bind(wnd.Gfx(), cam.GetMatrix());

	nano.Draw(wnd.Gfx());
	nano2.Draw(wnd.Gfx());

	light.Draw(wnd.Gfx());

	plane.Draw(wnd.Gfx());

	while (const auto e = wnd.kbd.ReadKey())//按下insert按键切换光标显示
	{
		if (e->IsPress())
		{
			continue;
		}

		switch (e->GetCode())
		{
		case VK_MENU:
			if (wnd.CursorEnabled())
			{
				wnd.DisableCursor();
				wnd.mouse.EnableRaw();
			}
			else
			{
				wnd.EnableCursor();
				wnd.mouse.DisableRaw();
			}
			break;
		case VK_F1:
			showDemoWindow = true;
			break;
		}
	}
	if (!wnd.CursorEnabled())//控制位置
	{
		if (wnd.kbd.KeyIsPressed('W'))
		{
			cam.Translate({ 0.0f,0.0f,dt });
		}
		if (wnd.kbd.KeyIsPressed('A'))
		{
			cam.Translate({ -dt,0.0f,0.0f });
		}
		if (wnd.kbd.KeyIsPressed('S'))
		{
			cam.Translate({ 0.0f,0.0f,-dt });
		}
		if (wnd.kbd.KeyIsPressed('D'))
		{
			cam.Translate({ dt,0.0f,0.0f });
		}
		if (wnd.kbd.KeyIsPressed(VK_SPACE))
		{
			cam.Translate({ 0.0f,dt,0.0f });
		}
		if (wnd.kbd.KeyIsPressed(VK_CONTROL))
		{
			cam.Translate({ 0.0f,-dt,0.0f });
		}
	}
	while (const auto delta = wnd.mouse.ReadRawDelta())//控制视角方向
	{
		if (!wnd.CursorEnabled())
		{
			cam.Rotate((float)delta->x, (float)delta->y);
		}
	}

	cam.SpawnControlWindow();
	light.SpawnControlWindow();
	ShowImguiDemoWindow();
	nano.ShowWindow("Model 1");
	nano2.ShowWindow("Model 2");
	plane.SpawnControlWindow(wnd.Gfx());

	//present
	wnd.Gfx().EndFrame();
}

void App::ShowImguiDemoWindow()//模型控制
{
	if (showDemoWindow)
	{
		ImGui::ShowDemoWindow(&showDemoWindow);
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