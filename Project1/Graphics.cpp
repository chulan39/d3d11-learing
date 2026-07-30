#include "Graphics.h"

#pragma comment(lib,"d3d11.lib")

Graphics::Graphics(HWND hWnd)
{
	//创建Swap Chain
	DXGI_SWAP_CHAIN_DESC sd = {};
	//自动匹配窗口大小创建缓冲区
	sd.BufferDesc.Width = 0;
	sd.BufferDesc.Height = 0;
	//像素格式采用BGRA8bit
	sd.BufferDesc.Format = DXGI_FORMAT_B8G8R8A8_UNORM;
	//刷新率（自动选择）
	sd.BufferDesc.RefreshRate.Numerator = 0;
	sd.BufferDesc.RefreshRate.Denominator = 0;
	//扫描线
	sd.BufferDesc.Scaling = DXGI_MODE_SCALING_UNSPECIFIED;
	sd.BufferDesc.ScanlineOrdering = DXGI_MODE_SCANLINE_ORDER_UNSPECIFIED;
	//多重采样（MSAA）（暂时不启用）
	sd.SampleDesc.Count = 1;
	sd.SampleDesc.Quality = 0;
	//缓冲区，用于渲染输出
	sd.BufferUsage = DXGI_USAGE_RENDER_TARGET_OUTPUT;
	//缓冲区数量（1表示双缓冲）
	sd.BufferCount = 1;
	sd.OutputWindow = hWnd;
	sd.Windowed = TRUE;//设置为窗口模式，FALSE为全屏模式
	sd.SwapEffect = DXGI_SWAP_EFFECT_DISCARD;
	sd.Flags = 0;

	//Create device and front/back buffers,and swap chain and rendering context
	D3D11CreateDeviceAndSwapChain(
		nullptr,
		D3D_DRIVER_TYPE_HARDWARE,
		nullptr,
		0,
		nullptr,
		0,
		D3D11_SDK_VERSION,
		&sd,
		&pSwap,
		&pDevice,
		nullptr,
		&pContext
	);
	//gain access to texture subresource in swap chain(back buffer)
	//SwapChain → BackBuffer → RTV → GPU 渲染 → Present()
	ID3D11Resource* pBackBuffer = nullptr;
	pSwap->GetBuffer(0, __uuidof(ID3D11Resource), reinterpret_cast<void**>(&pBackBuffer));
	pDevice->CreateRenderTargetView(
		pBackBuffer,
		nullptr,
		&pTarget
	);
	pBackBuffer->Release();
}

Graphics::~Graphics()
{
	if (pContext != nullptr)
	{
		pContext->Release();
	}
	if (pSwap != nullptr)
	{
		pSwap->Release();
	}
	if (pDevice != nullptr)
	{
		pDevice->Release();
	}	
	if (pTarget != nullptr)
	{
		pTarget->Release();
	}
}

void Graphics::EndFrame()
{
	pSwap->Present(1u, 0u);
}
