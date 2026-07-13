#pragma once
#include <unordered_map>
#include <Windows.h>
#include <string>

//消息映射，将窗口消息ID映射到字符串
class WindowsMessageMap
{
public:
	WindowsMessageMap();
	std::wstring operator()(DWORD msg, WPARAM wp, LPARAM lp)const;
private:
	std::unordered_map<DWORD, std::wstring> map;
};