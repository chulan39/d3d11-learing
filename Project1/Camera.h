#pragma once
#include "Graphics.h"

class Camera
{
public:
	DirectX::XMMATRIX GetMatrix() const noexcept;
	void SpawnControlWindow() noexcept;
	void Reset() noexcept;
private:
	float r = 20.0f;//离原点距离
	float theta = 0.0f;
	float phi = 0.0f;//绕原点旋转角度
	float pitch = 0.0f;
	float yaw = 0.0f;
	float roll = 0.0f;//摄像机旋转
};