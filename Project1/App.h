#pragma once
#include "Window.h"
#include "ChiliTimer.h"

class App
{
public:
	App();
	int Go();//初始化逻辑
private:
	void DoFrame();
private:
	Window wnd;
	ChiliTimer timer;
};