#pragma once
#include <chrono>

class Timer
{
public:
	Timer(const char* name);

	~Timer();

	void stop();

private:
	const char* m_name;
	bool m_stopped;
	std::chrono::time_point<std::chrono::high_resolution_clock> m_startTimePoint;
	std::chrono::time_point<std::chrono::high_resolution_clock> m_endTimerPoint;
};