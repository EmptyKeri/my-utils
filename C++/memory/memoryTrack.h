/* Note: Learned from cherno and created by keri
request like:
void* operator new(size_t size)
{
	s_AllocationMetrics.TotalAllocated += size;
	return malloc(size);
}

void operator delete(void* memory, size_t size)
{
	s_AllocationMetrics.TotalFreed += size;
	free(memory);
}

usage like:
int main()
{
	PrintMemoryUsage();
	{
		std::unique_ptr<std::string> up = std::make_unique<std::string>();
		PrintMemoryUsage();
	}
	PrintMemoryUsage();
	std::cin.get();
}
*/
#pragma once
#include "pch.h"


struct AllocationMetrics
{
	uint32_t TotalAllocated = 0;
	uint32_t TotalFreed = 0;

	uint32_t CurrentUsage() { return TotalAllocated - TotalFreed; }
};

static AllocationMetrics s_AllocationMetrics;

static void PrintMemoryUsage()
{
	std::cout << "Memory Usage: " << s_AllocationMetrics.CurrentUsage() << " bytes\n";
}

