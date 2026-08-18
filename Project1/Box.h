#pragma once
#include "DrawableBase.h"

class Box :public DrawableBase<Box>
{
public:
	Box(Graphics& gfx, std::mt19937& rng,
		std::uniform_real_distribution<float>& adist,
		std::uniform_real_distribution<float>& ddist,
		std::uniform_real_distribution<float>& odist,
		std::uniform_real_distribution<float>& rdist,
		std::uniform_real_distribution<float>& bdist,
		DirectX::XMFLOAT3 material);
	void Update(float dt) noexcept override;
	DirectX::XMMATRIX GetTransformXM() const noexcept override;
private:
	// positional
	float r;        // 半径（距离原点的距离）
	float roll = 0.0f;   // 绕自身 Z 轴旋转角度
	float pitch = 0.0f;  // 绕自身 X 轴旋转角度
	float yaw = 0.0f;    // 绕自身 Y 轴旋转角度
	float theta;    // 球坐标角度（绕 Y 轴）
	float phi;      // 球坐标角度（绕 Z 轴）
	float chi;      // 球坐标角度（绕 X 轴）
	// speed (delta/s)
	float droll;
	float dpitch;
	float dyaw;//box的角速度
	float dtheta;
	float dphi;
	float dchi;//世界角速度

	DirectX::XMFLOAT3X3 mt;
};