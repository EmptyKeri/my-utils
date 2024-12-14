#pragma once
#include "pch.h"

template<typename T, size_t size>
class Array
{
public:
	constexpr int Size() const { return size; };

	T& operator[](size_t index) { return m_Data[index]; }
	const T& operator[](size_t index) const { return m_Data[index]; }

	T* Data() { return m_Data; };
	const T* Data() const { return m_Data; };
private:
	T m_Data[size];
};