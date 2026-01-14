#pragma once  
#include <stdint.h>  

class Vector {  
private:  
	uint32_t* array;  
	uint64_t capacity = 0; 
public:  
	uint64_t size = 0;
	// =============================== Constructors ===============================
	// Default constructor
	Vector()   
		: size(0)  
		, capacity(10)  
	{  
		array = new uint32_t[capacity];  
	}  

	// Constructor with size parameter
	Vector(uint64_t size) {  
		this->size = size;  
		this->capacity = size;  
		array = new uint32_t[capacity];  
		for (uint64_t i = 0; i < size; ++i) {
			array[i] = 0;
		}
	}  

	// Copy constructor  
	Vector(const Vector& other) {  
		capacity = other.capacity;  
		size = other.size;  
		array = new uint32_t[capacity];  
		for (uint64_t i = 0; i < size; ++i) {  
			array[i] = other.array[i];  
		}  
	}  

	// Move constructor  
	Vector(Vector&& other) noexcept {  
		array = other.array;  
		capacity = other.capacity;  
		size = other.size;  

		// Leave other in destructible state  
		other.array = nullptr;  
		other.capacity = 0;  
		other.size = 0;  
	}

	// ================================ Operators ===============================
	// Copy assignment operator  
	Vector& operator=(const Vector& other) {  
		if (this != &other) {  
			delete[] array;  
			capacity = other.capacity;  
			size = other.size;  
			array = new uint32_t[capacity];  
			for (uint64_t i = 0; i < size; ++i) {  
				array[i] = other.array[i];  
			}  
		}  
		return *this;  
	}  

	// Move assignment operator  
	Vector& operator=(Vector&& other) noexcept {  
		if (this != &other) {  
			delete[] array;  
			array = other.array;  
			capacity = other.capacity;  
			size = other.size;  

			// Leave other in destructible state  
			other.array = nullptr;  
			other.capacity = 0;  
			other.size = 0;  
		}  
		return *this;  
	}  

	~Vector() {  
		delete[] array;  
	};  

	/*// Bitwise AND
	Vector operator&(const Vector& other) const {
		uint64_t result_size = std::min(size, other.size);
		Vector result(result_size);
		result.size = result_size;

		for (uint64_t i = 0; i < result_size; ++i) {
			result[i] = array[i] & other.array[i];
		}

		return result;
	}

	// Bitwise OR
    Vector operator|(const Vector& other) const {  
		Vector result(std::min(size, other.size));  

		for (uint64_t i = 0; i < result.get_size(); ++i) {  
			result[i] = array[i] | other[i];  
		}  

		return result;  
    }*/

	// =============================== Methods ===============================
	// Insert a digit at the end of the vector
	void push_back(const uint32_t digit) {  
		if (capacity == size) {  
			capacity = 2 * capacity;  
			uint32_t* new_array = new uint32_t[capacity];  

			for (uint64_t i = 0; i < size; ++i) {  
				new_array[i] = array[i];  
			}  

			delete[] array;  
			array = new_array;  
		}  

		array[size] = digit;
		++size;
	}  

	// Insert a digit at the beginning of the vector
	void insert(const uint32_t digit) {
		if (capacity == size) {
			capacity = 2 * capacity;
			uint32_t* new_array = new uint32_t[capacity];

			for (uint64_t i = 0; i < size; ++i) {
				// Shift to the right by one cell in a new vector, when copying the old vector
				new_array[i + 1] = array[i];
			}

			delete[] array;
			array = new_array;
		}
		else {
			for (int64_t i = size - 1; i >= 0; --i) {
				// Shift right by 1, backwards so that the data won't be overwritten as the elements are shifted in one array
				array[i + 1] = array[i];
			}
		}

		array[0] = digit;
		++size;
	}

	void reverse() {
		for (int64_t i = 0; i < size / 2; ++i) {
			uint32_t temp = array[i];
			array[i] = array[size - i - 1];
			array[size - i - 1] = temp;
		}
	}

	uint32_t* begin() {
		return array;
	}

	const uint32_t* begin() const {
		return array;
	}

	uint64_t get_size() const {
		return size;
	}

	uint32_t& operator[](uint64_t x) {
		return array[x];
	}


	const uint32_t& operator[](uint64_t x) const {
		return array[x];
	}

	uint32_t& back() {
		return array[size - 1];
	}

	const uint32_t& back() const {
		return array[size - 1];
	}

	void pop_back() {
		if (size > 0) {
			--size;
		}
	}

	// ================================ Comparators ================================
	bool empty() const {
		return size == 0;
	}

	bool operator==(const Vector& other) const {  
		if (size != other.size) {  
			return false;  
		}  

		for (uint64_t i = 0; i < size; ++i) {  
			if (array[i] != other.array[i]) {  
				return false;  
			}  
		}  

		return true;  
	}  
};
