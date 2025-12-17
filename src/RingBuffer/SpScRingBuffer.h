#pragma once

#include <cstdlib>
#include <cstdio>
#include <atomic>
#include <type_traits>
#include <exception>
#include <algorithm>

// Made to work with a Single Producer and a Single Consumer

template<typename T>
struct SpScRingBuffer
{
	SpScRingBuffer(size_t capacity);
	~SpScRingBuffer();

	SpScRingBuffer(const SpScRingBuffer&) = delete;
	SpScRingBuffer& operator=(const SpScRingBuffer&) = delete;
	
	bool push(T);
	bool pop(T&);

	T* m_data = nullptr;
	size_t m_capacity = 0;

	std::atomic<size_t> head{0};
	std::atomic<size_t> tail{0};
};

template<typename T>
inline SpScRingBuffer<T>::SpScRingBuffer(size_t capacity)
{
	static_assert(std::is_trivially_copyable_v<T>, "RingBuffer must have Trivial T");
	size_t modified_capacity = capacity;

	modified_capacity = std::max(modified_capacity, (size_t)4);

	if ((modified_capacity & (modified_capacity - 1))!=0)
	{
		int shiftWidth = 0;
		size_t tmp = modified_capacity;
		while (tmp != 0)
		{
			shiftWidth++;
			tmp >>= 1;
		}
		modified_capacity = size_t(1) << shiftWidth;
	}


	m_capacity = modified_capacity;
	m_data = (T*)malloc(modified_capacity*sizeof(T));

	if (m_data == nullptr)
	{
		throw std::bad_alloc();
	}
}

template<typename T>
inline SpScRingBuffer<T>::~SpScRingBuffer()
{
	free((void*)m_data);
}

template<typename T>
inline bool SpScRingBuffer<T>::push(T value)
{
	size_t h = head.load();
	size_t t = tail.load();

	size_t nextIndex = (h + 1) & (m_capacity-1);
	if (nextIndex == t)
		return false;

	m_data[h] = value;
	head.store(nextIndex);
	return true;
}

template<typename T>
inline bool SpScRingBuffer<T>::pop(T& returnValue)
{
	size_t h = head.load();
	size_t t = tail.load();

	if (t == h)
		return false;

	returnValue = m_data[t];
	tail.store((t + 1) & (m_capacity - 1));
	return true;
}
