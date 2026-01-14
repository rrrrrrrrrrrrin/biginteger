#pragma once  
#include <stdint.h>  
#include <string>

class VectorStr {
private:
	std::string* array;
	uint64_t capacity = 0;
	uint64_t size = 0;
public:
	// =============================== Constructors ===============================
	// Default constructor
	VectorStr()
		: size(0)
		, capacity(10)
	{
		array = new std::string[capacity];
	}

	// Constructor with size parameter
	VectorStr(uint64_t size) {
		this->size = 0;
		this->capacity = size;
		array = new std::string[capacity];
	}

	// Copy constructor  
	VectorStr(const VectorStr& other) {
		capacity = other.capacity;
		size = other.size;
		array = new std::string[capacity];
		for (uint64_t i = 0; i < size; ++i) {
			array[i] = other.array[i];
		}
	}

	// Move constructor  
	VectorStr(VectorStr&& other) noexcept {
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
	VectorStr& operator=(const VectorStr& other) {
		if (this != &other) {
			delete[] array;
			capacity = other.capacity;
			size = other.size;
			array = new std::string[capacity];
			for (uint64_t i = 0; i < size; ++i) {
				array[i] = other.array[i];
			}
		}
		return *this;
	}

	// Move assignment operator  
	VectorStr& operator=(VectorStr&& other) noexcept {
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

	~VectorStr() {
		delete[] array;
	};

	// =============================== Methods ===============================
	// Insert a digit at the end of the vector
	void push_back(const std::string ch) {
		if (capacity == size) {
			capacity = 2 * capacity;
			std::string* new_array = new std::string[capacity];

			for (uint64_t i = 0; i < size; ++i) {
				new_array[i] = array[i];
			}

			delete[] array;
			array = new_array;
		}

		array[size] = ch;
		++size;
	}

	// Insert a digit at the beginning of the vector
	void insert(const std::string ch) {
		if (capacity == size) {
			capacity = 2 * capacity;
			std::string* new_array = new std::string[capacity];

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

		array[0] = ch;
		++size;
	}

	std::string* begin() {
		return array;
	}

	const std::string* begin() const {
		return array;
	}

	uint64_t get_size() const {
		return size;
	}

	std::string& operator[](uint64_t x) {
		return array[x];
	}

	const std::string& operator[](uint64_t x) const {
		return array[x];
	}

	// ================================ Comparators ================================
	bool operator==(const VectorStr& other) const {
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
