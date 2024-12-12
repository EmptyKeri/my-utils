#include "pch.h"
#include "myTimer.h"

Timer::Timer(const char* name)
	: m_name(name), m_stopped(false)
{
	m_startTimePoint = std::chrono::high_resolution_clock::now();
}

Timer::~Timer()
{
	if (!m_stopped)
		stop();
}

void Timer::stop()
{
	m_endTimerPoint = std::chrono::high_resolution_clock::now();

	auto start = std::chrono::time_point_cast<std::chrono::microseconds>(m_startTimePoint).time_since_epoch().count();
	auto end = std::chrono::time_point_cast<std::chrono::microseconds>(m_endTimerPoint).time_since_epoch().count();

	auto duration = end - start;
	double ms = duration * 0.001;

	std::cout << m_name << ": " << duration << "us (" << ms << " ms)" << std::endl;
	m_stopped = true;
}

