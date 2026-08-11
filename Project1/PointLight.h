#pragma once
#pragma once
#include "Graphics.h"
#include "SolidSphere.h"
#include "ConstantBuffers.h"

class PointLight
{
public:
	PointLight(Graphics& gfx, float radius = 0.5f);
	void SpawnControlWindow() noexcept;
	void Reset() noexcept;
	void Draw(Graphics& gfx) const noexcept(!IS_DEBUG);
	void Bind(Graphics& gfx) const noexcept;
private:
	struct PointLightCBuf
	{
		DirectX::XMFLOAT3 pos;
		float padding;//填充数据
	};
private:
	DirectX::XMFLOAT3 pos = { 0.0f,0.0f,0.0f };;//光源位置
	mutable SolidSphere mesh;//球状网格（照射范围）
	mutable PixelConstantBuffer<PointLightCBuf> cbuf;//更新缓存
};