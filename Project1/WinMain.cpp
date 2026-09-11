#include "App.h"
#include <sstream>
#include "ChiliUtil.h"

//windows GUI³ÌÐòÈë¿Ú
int CALLBACK wWinMain(
	HINSTANCE hInstance,
	HINSTANCE hPrevInstance,
	LPWSTR     lpCmdLine,
	int		  nCmdShow)
{
	try
	{
		std::string cmd = ToNarrow(lpCmdLine ? lpCmdLine : L"");
		return App{ cmd }.Go();
	}

	catch (const ChiliException& e)
	{
		MessageBoxA(nullptr, e.what(), e.GetType(), MB_OK | MB_ICONEXCLAMATION);
	}
	catch (const std::exception& e)
	{
		MessageBoxA(nullptr, e.what(), "Standard Exception", MB_OK | MB_ICONEXCLAMATION);
	}
	catch (...)
	{
		MessageBoxA(nullptr, "No details available", "Unknown Exception", MB_OK | MB_ICONEXCLAMATION);
	}
	return -1;

	/*Window wnd(800, 300, L"Donkey Fart Box");

	//message pump
	MSG msg;
	BOOL gResult;
	while ((gResult=GetMessage(&msg, nullptr, 0, 0)) > 0)
	{
		TranslateMessage(&msg);
		DispatchMessage(&msg);
	}

	if (gResult == -1)
	{
		return -1;
	}
	
	return msg.wParam;*/
}