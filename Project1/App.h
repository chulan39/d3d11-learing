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
	//Model stone{ wnd.Gfx(),"Models\\stone\\stone.obj" };
	Model gobber{ wnd.Gfx(),"Models\\gobber\\GoblinX.obj" };
	//Model wall{ wnd.Gfx(),"Models\\brick_wall\\brick_wall.obj" };
	//TestPlane tp{ wnd.Gfx(),1.0 };
	//Model nano{ wnd.Gfx(),"Models\\nano_textured\\nanosuit.obj" };
};