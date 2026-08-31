#pragma once
#include "Window.h"
#include "ChiliTimer.h"
#include "ImguiManager.h"
#include "Camera.h"
#include "PointLight.h"
#include "TestPlane.h"
#include "Mesh.h"
#include <set>

class App
{
public:
	App();
	int Go();//初始化逻辑
	~App();
private:
	void DoFrame();
	void ShowImguiDemoWindow();
	void ShowRawInputWindow();
private:
	bool showDemoWindow = false;
	ImguiManager imgui;
	Window wnd;
	ChiliTimer timer;
	float speed_factor = 1.0f;
	Camera cam;
	PointLight light;
	Model nano{ wnd.Gfx(),"Models\\nano_textured\\nanosuit.obj"};
	Model nano2{ wnd.Gfx(),"Models\\nano_textured\\nanosuit.obj" };
	TestPlane plane;
};