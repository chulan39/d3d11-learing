#include "window.h"

//windows GUI³ÌĞòÈë¿Ú
int CALLBACK WinMain(
	HINSTANCE hInstance,
	HINSTANCE hPrevInstance,
	LPSTR     IpCmdLine,
	int		  nCmdShow)
{
	Window wnd( 800, 300, L"Donkey Fart Box");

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
	
	return msg.wParam;
}