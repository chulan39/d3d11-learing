//实现批量修复贴图，解决渲染时凹凸效果反转的问题。(反转y)	

#pragma once

#include "Surface.h"
#include <string>
#include <DirectXMath.h>


class TexturePreprocessor
{
public:
	static void FlipYAllNormalMapsInObj(const std::string& objPath);
	static void FlipYNormalMap(const std::string& pathIn, const std::string& pathOut);
	static void ValidateNormalMap(const std::string& pathIn, float thresholdMin, float thresholdMax);
	static void MakeStripes(const std::string& pathOut, int size, int stripeWidth);
private:
	template<typename F>
	static void TransformFile(const std::string& pathIn, const std::string& pathOut, F&& func);
	template<typename F>
	static void TransformSurface(Surface& surf, F&& func);
	static DirectX::XMVECTOR ColorToVector(Surface::Color c) noexcept;
	static Surface::Color VectorToColor(DirectX::FXMVECTOR n) noexcept;
};