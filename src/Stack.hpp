#pragma once

#include <array>
#include <optional>

typedef unsigned int ui;

template <typename T>
class Stack
{
public:
	static const ui MAX_STACK_SIZE = 2048;

private:
	std::array<T, MAX_STACK_SIZE> m_data;
	ui m_size;

public:
	Stack() : m_data({}), m_size(0) {}

	void push_back(const T &element)
	{
		if (m_size < MAX_STACK_SIZE)
			m_data[m_size++] = element;
	}

	void pop_back()
	{
		if (m_size == 0)
			return;
		m_data[--m_size] = T();
	}

	ui current_size()
	{
		return m_size;
	}

	std::optional<T> get_last_element()
	{
		if (m_size == 0)
		{
			return std::nullopt;
		}

		return m_data[m_size - 1];
	}
};