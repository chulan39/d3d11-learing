#pragma once
#include "RenderQueuePass.h"
#include "Job.h"
#include <vector>
#include "PixelShader.h"
#include "VertexShader.h"
#include "Stencil.h"
#include "Rasterizer.h"
#include "Source.h"
#include "RenderTarget.h"
#include "Blender.h"
#include "NullPixelShader.h"
#include "ShadowRasterizer.h"

class Graphics;

namespace Rgph
{
	class ShadowMappingPass : public RenderQueuePass
	{
	public:
		void BindShadowCamera(const Camera& cam) noexcept
		{
			pShadowCamera = &cam;
		}
		ShadowMappingPass(Graphics& gfx, std::string name)
			:
			RenderQueuePass(std::move(name))
		{
			using namespace Bind;
			pShadowMap = std::make_shared<ShaderInputDepthStencil>(gfx, 3, DepthStencil::Usage::ShadowDepth);
			depthStencil = pShadowMap;
			AddBind(VertexShader::Resolve(gfx, "Solid_VS.cso"));
			AddBind(NullPixelShader::Resolve(gfx));
			AddBind(Stencil::Resolve(gfx, Stencil::Mode::Off));
			AddBind(Blender::Resolve(gfx, false));
			AddBind(std::make_shared<Bind::ShadowRasterizer>(gfx, 50, 2.0f, 0.1f));
			RegisterSource(DirectBindableSource<Bind::DepthStencil>::Make("map", depthStencil));
		}
		void Execute(Graphics& gfx) const noxnd override
		{
			pShadowMap->Unbind(gfx);
			depthStencil->Clear(gfx);
			pShadowCamera->BindToGraphics(gfx);
			RenderQueuePass::Execute(gfx);
		}
		void DumpShadowMap(Graphics& gfx, const std::string& path) const
		{
			depthStencil->ToSurface(gfx).Save(path);
		}
	private:
		std::shared_ptr<Bind::ShaderInputDepthStencil> pShadowMap;
		const Camera* pShadowCamera = nullptr;
	};
}