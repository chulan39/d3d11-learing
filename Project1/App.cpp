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
	const float t = timer.Peek();
	std::wostringstream oss;
	oss << L"Time elapsed:" << std::setprecision(1)<<std::fixed<<t<<L"s";
	wnd.SetTitle(oss.str());
}