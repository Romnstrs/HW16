
#include <iostream>

class MyVector {

	MyVector(MyVector&& other) = delete;
	MyVector& operator-(MyVector&&) = delete;

public:
	MyVector(const unsigned s = 0, const int valueByDefault = 0)
		: data(nullptr), m_size(s), m_capacity(2*s)
	
	{
		int* data = new int[m_capacity];
		for (unsigned int i = 0; i < m_capacity; ++i)
		{
			data[i] = valueByDefault;
		}
	}

	MyVector(const MyVector& other) : MyVector() {
		
		if (!other.m_capacity)
			return;

		data = new int[other.m_capacity];

		m_capacity = other.m_capacity;
		m_size = other.m_size;

		for (unsigned int i = 0; i < m_size; ++i)
		{
			data[i] = other.data[i];
		}
	}

	MyVector& operator=(const MyVector& other) {

		if (this == &other)
			return *this;
	

		if (data) {
			delete[] data;
			data = nullptr;
		}
		
		m_capacity = other.m_capacity;
		m_size = other.m_size;

		if (other.m_capacity == 0) {
			return *this;
		}

		data = new int[other.m_capacity];

		for (unsigned int i = 0; i < m_size; ++i)
		{
			data[i] = other.data[i];
		}
	}



	~MyVector() {
		clear();
	}
	
	void clear() {
		if (data) {
			delete[] data;
		data = nullptr;
		}
	}

	int& operator[](const unsigned index) {
		return data[index];
	}

	void push_back(const unsigned s, const int newValue) {
		MyVector copy;
		copy.m_size = m_size + 1;
		copy.data = new int[copy.m_size];
		copy_vector(copy.data, data, s);
		copy[s] = newValue;
		clear();
		data = copy.data;
	}

	void copy_vector(int*& to, const int* from, const unsigned size) {
		for (unsigned int i = 0; i < size; ++i)
		{
			to[i] = from[i];
		}
	}

	unsigned getSize() {
		return m_size;
	}

	int* getData() {
		return data;
	}

private:
	unsigned m_size = 0;
	unsigned m_capacity = 0;
	int* data = nullptr;
};

void create_vector(int*& vec, const unsigned size, const int valueByDefault = 0);
int* create_vector(const unsigned size, const int valueByDefault = 0);
void delete_vector(int* vec);
void push_back_in_vector(int*& vec, const unsigned size, const int newValue);
void copy_vector(int*& to, const int* from, const unsigned size);
int& at_vector(int* const vec, const unsigned index);

void swap_items(int& a, int& b);
void swap_items(int* const a, int* const b);
void swap_items(int* const vec, const unsigned aIndex, const unsigned bIndex);


void create_vector(int*& vec, const unsigned size, const int valueByDefault) {
	if (vec) {
		delete[] vec;
	}
	vec = new int[size];
	for (unsigned int i = 0; i < size; ++i)
	{
		vec[i] = valueByDefault;
	}
}

int* create_vector(const unsigned size, const int valueByDefault) {
	int* vec = new int[size];
	for (unsigned int i = 0; i < size; ++i)
	{
		vec[i] = valueByDefault;
	}
	return vec;
}

void delete_vector(int* vec) {
	if (vec) {
		delete[] vec;
		vec = nullptr;
	}
}

void push_back_in_vector(int*& vec, const unsigned size, const int newValue) {
	int* copy = create_vector(size + 1);
	copy_vector(copy, vec, size);
	copy[size] = newValue;
	delete_vector(vec);
	vec = copy;
}

void copy_vector(int*& to, const int* from, const unsigned size) {
	for (unsigned int i = 0; i < size; ++i)
	{
		to[i] = from[i];
	}
}

int& at_vector(int* const vec, const unsigned index) {
	return vec[index];
}

void swap_items(int& a, int& b) {
	int temp = a;
	a = b;
	b = temp;
}

void swap_items(int* const a, int* const b) {
	int temp = *a;
	*a = *b;
	*b = temp;
}

void swap_items(int* const vec, const unsigned aIndex, const unsigned bIndex) {
	int& a = at_vector(vec, aIndex);
	int& b = at_vector(vec, bIndex);
	swap_items(a, b);
}


int main() {
	MyVector dyVector;
}