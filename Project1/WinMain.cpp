#include "window.h"
#include <sstream>

//windows GUI³ÌÐòÈë¿Ú
int CALLBACK wWinMain(
	HINSTANCE hInstance,
	HINSTANCE hPrevInstance,
	PWSTR     lpCmdLine,
	int		  nCmdShow)
{
	try
	{
		Window wnd( 800, 300, L"Donkey Fart Box");

		MSG msg;
		BOOL gResult;
		while ((gResult = GetMessage(&msg, nullptr, 0, 0)) > 0)
		{
			TranslateMessage(&msg);
			DispatchMessage(&msg);

			static int k = 0;
			while (!wnd.mouse.IsEmpty())//¼ì²âÊó±ê°´¼ü
			{
				const auto e = wnd.mouse.Read();
				std::wostringstream oss;
				switch (e.GetType())
				{
				/*case Mouse::Event::Type::Leave:
					wnd.SetTitle(L"Gone!");
					break;
				case Mouse::Event::Type::Move:
					std::wostringstream oss;
					oss << L"Mouse Position:(" << e.GetPosX() << L"," << e.GetPosY() << L")";
					wnd.SetTitle(oss.str());
					break;*/
				case Mouse::Event::Type::WheelUp:
					oss << L"up:" << ++k;
					wnd.SetTitle(oss.str());
					break;
				case Mouse::Event::Type::WheelDown:
					oss << L"Dn:" << --k;
					wnd.SetTitle(oss.str());
					break;
				case Mouse::Event::Type::WheelPress:
					wnd.SetTitle(L"middle!");
					break;
				}
			}

			if (wnd.kbd.KeyIsPressed(VK_MENU))//¼ì²â¼üÅÌÊäÈë
			{
				MessageBoxA(nullptr, "Someting happon!", "Space Key Was Pressed", MB_OK | MB_ICONEXCLAMATION);
			}
		}

		if (gResult == -1)
		{
			return -1;
		}
		return msg.wParam;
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