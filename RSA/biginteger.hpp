#pragma once
#include <string>
#include <stdint.h> // For uint64_t
#include <stdexcept> // For std::invalid_argument
#include <iostream>

#include "vector.hpp"

enum class biginteger_base {
	dec,
	hex
};

class BigInteger {
private:
	signed char sign;
	Vector big_integer; // Stores digits in reverse order (see constructors)

public:
	// ==================================== Helper Functions ==================================
	void normalize();
	void remove_leading_zeros();

	// ====================================== Constructors ==================================
	// Default constructor
	BigInteger();

	// Signed integer constructor
	BigInteger(int integer);

	// Unsigned integer constructor
	BigInteger(unsigned int integer);

	// Signed long constructor
	BigInteger(long integer);

	// Unsigned integer constructor
	BigInteger(unsigned long integer);

	// Signed long long constructor
	BigInteger(long long integer);

	// Unsigned long long constructor
	BigInteger(unsigned long long integer);

	// Copy constructor
	BigInteger(const BigInteger& other);

	// Move constructor
	BigInteger(BigInteger&& other) noexcept;

	// ====================================== Operators ====================================
	// Copy assignment operator
	BigInteger& operator=(const BigInteger& other);
	
	// Move assignment operator
	BigInteger& operator=(BigInteger&& other) noexcept;

	//// Bitwise AND
	//BigInteger operator&(const BigInteger& other) const;

	//// Bitwise shift right (division by shift*2)
	//BigInteger& operator>>=(int shift);

	//// Bitwise shift left (multiplication by shift*2)
	//BigInteger& operator<<=(int shift);

	// ==================================== Comparators ===================================
	bool is_equal(const BigInteger& other) const;
	bool is_less(const BigInteger& other) const;

	// =================================== Arithmetics ==================================
	BigInteger operator+() const;

	BigInteger& operator+=(const BigInteger& other);
	BigInteger operator+(const BigInteger& other) const;
	BigInteger operator+(int other) const;
	friend BigInteger operator+(int lhs, const BigInteger& rhs);

	// Prefix increment
	BigInteger& operator++();

	// Postfix increment
	BigInteger operator++(int);

	BigInteger operator-() const;

	BigInteger& operator-=(const BigInteger& other);
	BigInteger operator-(const BigInteger& other) const;

	// Prefix decrement
	BigInteger& operator--();

	// Postfix decrement
	BigInteger operator--(int);

	BigInteger& operator*=(const BigInteger& other);
	BigInteger operator*(const BigInteger& other) const;

	// Division Helper Functions
	BigInteger extract_subvector(int64_t start, int64_t length);
	void subtract_subvector_keep_size(int64_t start, const BigInteger& subvector);
	void subtract_subvector(int64_t start, const BigInteger& subvector);

	BigInteger& operator/=(const BigInteger& other);
	BigInteger operator/(const BigInteger& other) const;

	BigInteger operator%=(const BigInteger& other);
	BigInteger operator%(const BigInteger& other) const;

	// ==================================== String Constructor =================================
	// Parse a substring of up to 9 digits into uint32_t
	static uint32_t parse_digits(const std::string& str, int32_t start, int64_t length) {
		uint32_t value = 0;
		for (int64_t i = 0; i < length; ++i) {
			if (std::isdigit(str[start + i]) == 0) {
				throw std::invalid_argument("");
			}

			value *= 10;
			value += str[start + i] - '0';
		}
		return value;
	}


	// Explicit constructor from string supporting decimal and hexadecimal systems
	explicit BigInteger(std::string str, biginteger_base base = biginteger_base::dec);

	// ===================================== Getters ===================================
	signed char get_sign() const;
	Vector get_integer() const;
};

// ===================================== Comparators ===================================
inline bool operator==(const BigInteger& left, const BigInteger& right) {
	return left.is_equal(right);
}

inline bool operator==(const long long left, const BigInteger& right) {
	return BigInteger(left).is_equal(right);
}

inline bool operator==(const BigInteger& left, const long long right) {
	return left.is_equal(BigInteger(right));
}

inline bool operator!=(const BigInteger& left, const BigInteger& right) {
	return !(left == right);
}

inline bool operator<(const BigInteger& left, const BigInteger& right) {
	return left.is_less(right);
}

inline bool operator>(const BigInteger& left, const BigInteger& right) {
	return right < left;
}

inline bool operator<=(const BigInteger& left, const BigInteger& right) {
	return !(right < left);
}

inline bool operator>=(const BigInteger& left, const BigInteger& right) {
	return !(left < right);
}

std::string chunk_to_string(const BigInteger& chunk);

// Free functions to_string, to_hex
std::string to_string(const BigInteger& integer);
std::string to_hex(const BigInteger& integer);
