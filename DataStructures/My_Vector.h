#ifndef MY_VECTOR_H
#define MY_VECTOR_H
template <typename T>
class My_Vector
{
private:
	T* arr;
	int capacity;
	int currentSize;
	void resize()
	{
		capacity *= 2;
		T* newarr = new T[capacity];
		for (int i = 0; i < currentSize; i++)
		{
			newarr[i] = arr[i];
		}
		delete[] arr;
		arr = newarr;
	}
public:
	My_Vector()
	{
		capacity = 10;
		currentSize = 0;
		arr = new T[capacity];
	}
	My_Vector(int capacity)
	{
		this->capacity = capacity;
		currentSize = 0;
		arr = new T[capacity];
	}
	My_Vector(const My_Vector<T>& custom)
	{
		this->capacity = custom.capacity;
		this->currentSize = custom.currentSize;
		this->arr = new T[capacity];
		for (int i = 0; i < currentSize; ++i)
		{
			this->arr[i] = custom.arr[i];
		}
	}

    bool removeAt(int index)
        {
            if (index < 0 || index >= currentSize)
            {
                return false;
            }
            for (int i = index; i < currentSize; ++i)
            {
                arr[i] = arr[i + 1];
            }

            currentSize--;
            return true;
        }
	void clear()
	{
		delete[] arr;
		capacity = 4;
		arr = new T[capacity];
		currentSize = 0;
	}
	~My_Vector()
	{
		delete[] arr;
	}
	My_Vector<T>& operator=(const My_Vector<T>& custom)
	{
		if (this == &custom)
		{
			return *this;
		}
		delete[] this->arr;

		this->capacity = custom.capacity;
		this->currentSize = custom.currentSize;
		this->arr = new T[capacity];
		for (int i = 0; i < currentSize; ++i)
		{
			this->arr[i] = custom.arr[i];
		}
		return *this;
	}
	int getSize() const
	{
		return currentSize;
	}
	bool isEmpty() const
	{
		return currentSize == 0;
	}
	void push_back(T item)
	{
		if (currentSize == capacity)
		{
			resize();
		}

		arr[currentSize++] = item;
	}
	T& get(int index) const
	{
		return arr[index];
	}
};







#endif
