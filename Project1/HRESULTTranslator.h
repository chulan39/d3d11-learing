#pragma once
#include <string>
#include <Windows.h>
#include <dxgi.h>
#include <d3d11.h>

class HRESULTTranslator
{
public:
    static std::string Translate(HRESULT hr) noexcept;

private:
    static std::string TranslateSystem(HRESULT hr)  noexcept;
};