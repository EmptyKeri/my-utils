#pragma once

// 规定传入类型int，其他可能报错
template<typename T>
class Vector
{
public:
	Vector()
	{
		// allocate 2 elements
		ReAlloc(2);
	}

	~Vector()
	{
		Clear(); // 手动调用每个对象的析构函数
		::operator delete(m_Data, m_Capacity * sizeof(T));
	}

	void PushBack(const T& value)
	{
		if (m_Size >= m_Capacity)
		{
			ReAlloc(m_Capacity + m_Capacity / 2);
		}
		m_Data[m_Size] = value;
		m_Size++;
	}

	void PushBack(T&& value)
	{
		if (m_Size >= m_Capacity)
		{
			ReAlloc(m_Capacity + m_Capacity / 2);
		}
		m_Data[m_Size] = std::move(value);
		m_Size++;
	}

	template<typename... Args>
	T& EmplaceBack(Args&&... args)
	{
		if (m_Size >= m_Capacity)
			ReAlloc(m_Capacity + m_Capacity / 2);
		
		// 利用placement new , 避免move
		new (&m_Data[m_Size]) T(std::forward<Args>(args)...);// std::forward 完美转发
		return m_Data[m_Size++];
	}

	void PopBack()
	{
		if (m_Size > 0)
		{
			m_Size--;
			m_Data[m_Size].~T();
		}
	}

	void Clear()
	{
		for (size_t i = 0; i < m_Size; i++)
			m_Data[i].~T();
		m_Size = 0;
	}

	T& operator[](size_t index) {
		if (index >= m_Size)
		{
			// assert
			__debugbreak();
		}
		return m_Data[index];
	};

	const T& operator[](size_t index) const {
		if (index >= m_Size)
		{
			// assert
			__debugbreak();
		}
		return m_Data[index];
	};

	size_t Size() const { return m_Size; };
private:
	void ReAlloc(size_t newCapacity)
	{
		// 1.allocate a new block of memory
		// 2.copy / move old elements into new block
		// 3.delete

		// 只malloc足够的内存，不构造函数
		T* newBlock = (T*)::operator new(newCapacity * sizeof(T));

		if (newCapacity < m_Size)
			m_Size = newCapacity;

		for (size_t i = 0; i < m_Size; i++)
			newBlock[i] = std::move(m_Data[i]);

		for (size_t i = 0; i < m_Size; i++)
			m_Data[i].~T();

		// 只是释放内存，不调用析构函数
		::operator delete(m_Data, m_Capacity * sizeof(T));
		m_Data = newBlock;
		m_Capacity = newCapacity;
	}
private:
	T* m_Data = nullptr;

	size_t m_Size = 0;
	size_t m_Capacity = 0;
};