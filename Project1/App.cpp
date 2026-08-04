//窗口实际运行
#include "App.h"

App::App()
	:
	wnd(800, 600, L"The Donkey Fart Box")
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

//处理每一帧的游戏逻辑
void App::DoFrame()
{
	const float c = sin(timer.Peek()) / 2.0f + 0.5f;
	wnd.Gfx().ClearBuffer(1.0f, 1.0f, 1.0f);
	wnd.Gfx().DrawTestTriangle();
	wnd.Gfx().EndFrame();
}