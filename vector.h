#ifndef VECTOR_H
#define VECTOR_H

#include <ostream>
#include <stdexcept>

template <typename T>
class Vector
{

private:
	int cap;
	int currentIndex;
	T* array;

	void validate()
	{
		if (currentIndex == cap)
		{
			cap *= 2;
			T* newArray = new T[cap];
			for (int i = 0; i < currentIndex; i++)
			{
				newArray[i] = array[i];
			}
			delete[] array;
			array = newArray;
		}
	}

public:

	Vector()
	{
		cap = 2;
		currentIndex = 0;
		array = new T[cap];
	}

	~Vector()
	{
		delete[] array;
	}

	int size()const
	{
		return currentIndex;
	}

	int capacity()const
	{
		return cap;
	}

	void clear()
	{
		currentIndex = 0;
	}

	bool empty()const
	{
		return currentIndex == 0;
	}

	void push_back(const T& element)
	{
		array[currentIndex] = element;
		currentIndex++;
		validate();
	}

	void insert(const int index, const T& element)
	{
		if (index > currentIndex || index < 0)
			throw std::out_of_range("Index is out of range.");

		if (index < currentIndex)
		{
			for (int i = currentIndex; i > index; i--)
			{
				array[i] = array[i - 1];
			}
		}
		
		array[index] = element;
		currentIndex++;
		validate();

	}

	void pop_back()
	{
		if (currentIndex >= 1)
			currentIndex--;
	}

	T& front()const
	{
		if (currentIndex == 0)
			throw std::out_of_range("The vector is empty.");
		return array[0];
	}

	T& at(const int index)const
	{
		if (index >= currentIndex || index < 0)
			throw std::out_of_range("Index is out of bounds.");
		return array[index];
	}

	friend std::ostream& operator<<(std::ostream& os, const Vector<T>& vector)
	{
		for (int i = 0; i < vector.currentIndex; i++)
		{
			os << vector.array[i] << " ";
		}
		return os;
	}

};

#endif
