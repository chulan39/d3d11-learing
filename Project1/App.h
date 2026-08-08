#pragma once
#include "Window.h"
#include "ChiliTimer.h"

class App
{
public:
	App();
	int Go();//初始化逻辑
	~App();
private:
	void DoFrame();
private:
	Window wnd;
	ChiliTimer timer;
	std::vector<std::unique_ptr<class Drawable>> drawables;
	static constexpr size_t nDrawables = 180;
};