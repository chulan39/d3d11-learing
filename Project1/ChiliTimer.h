//建立帧计时器，保证游戏循环里每一帧都能得到稳定的 delta time
#pragma once
#include <chrono>

class ChiliTimer
{
public:
	ChiliTimer();
	float Mark();
	float Peek() const;
private:
	std::chrono::steady_clock::time_point last;
};