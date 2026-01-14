#include <iostream>

#include "vector_string.hpp"
#include "biginteger.hpp"

// ==================================== Helper Functions ==================================
void BigInteger::normalize() {
	big_integer = Vector();
	big_integer.push_back(0);
	sign = 1;
}

void BigInteger::remove_leading_zeros() {
	uint64_t size = big_integer.get_size();

	if (size == 0) {
		normalize();
		return;
	}

	// Find the index of the first non-zero digit (big_integer is reversed so leading zeros are least significant)
	int64_t last_non_zero = static_cast<int64_t>(size) - 1;
	while (last_non_zero >= 0 && big_integer[last_non_zero] == 0) {
		--last_non_zero;
	}

	// Normalize: if all digits are zero return 0, sign = 1
	if (last_non_zero < 0) {
		normalize();
		return;
	}
	
	int64_t new_size = last_non_zero + 1;
	if (new_size < size) {
		// Create a new Vector without leading zeros
		Vector new_big_integer(new_size);
		for (int64_t i = 0; i < new_size; ++i) {
			new_big_integer[i] = big_integer[i];
		}

		// Replace the old big_integer with the new one
		big_integer = std::move(new_big_integer);
	}
}

// ====================================== Constructors ==================================
// Default constructor
BigInteger::BigInteger()
{
	normalize();
};

// Signed integer constructor
BigInteger::BigInteger(int integer) {
	sign = (integer < 0) ? -1 : 1;

	if (integer == 0) {
		normalize();
	}
	else {
		unsigned int abs_integer = (integer < 0) ? -integer : integer;
		big_integer = Vector();
		while (abs_integer > 0) {
			big_integer.push_back(static_cast<uint32_t>(abs_integer % 1000000000));
			abs_integer /= 1000000000;
		}
	}
}

// Unsigned integer constructor
BigInteger::BigInteger(unsigned int integer) {
	if (integer == 0) {
		normalize();
	}
	else {
		sign = 1;
		big_integer = Vector();
		while (integer > 0) {
			big_integer.push_back(static_cast<uint32_t>(integer % 1000000000));
			integer /= 1000000000;
		}
	}
}

// Signed long constructor
BigInteger::BigInteger(long integer) {
	sign = (integer < 0) ? -1 : 1;
	if (integer == 0) {
		normalize();
	}
	else {
		uint64_t abs_integer = (integer < 0) ? static_cast<uint64_t>(-integer) : static_cast<uint64_t>(integer);
		big_integer = Vector();
		while (abs_integer > 0) {
			big_integer.push_back(static_cast<uint32_t>(abs_integer % 1000000000));
			abs_integer /= 1000000000;
		}
	}
}

// Unsigned integer constructor
BigInteger::BigInteger(unsigned long integer) {
	if (integer == 0) {
		normalize();
	}
	else {
		sign = 1;
		big_integer = Vector();
		while (integer > 0) {
			big_integer.push_back(uint32_t(integer % 1000000000));
			integer /= 1000000000;
		}
	}
}

// Signed long long constructor
BigInteger::BigInteger(long long integer) {
	sign = (integer < 0) ? -1 : 1;
	if (integer == 0) {
		normalize();
	}
	else {
		uint64_t abs_integer = (integer < 0) ? static_cast<uint64_t>(-integer) : static_cast<uint64_t>(integer);
		big_integer = Vector();
		while (abs_integer > 0) {
			big_integer.push_back(static_cast<uint32_t>(abs_integer % 1000000000));
			abs_integer /= 1000000000;
		}
	}
}

// Unsigned long long constructor
BigInteger::BigInteger(unsigned long long integer) {
	if (integer == 0) {
		normalize();
	}
	else {
		sign = 1;
		big_integer = Vector();
		while (integer > 0) {
			big_integer.push_back(uint32_t(integer % 1000000000));
			integer /= 1000000000;
		}
	}
}

// Copy constructor
BigInteger::BigInteger(const BigInteger& other) {
	sign = other.sign;
	big_integer = other.big_integer; // Copy constructor in Vector exists
}

// Move constructor
BigInteger::BigInteger(BigInteger&& other) noexcept
	: sign(other.sign)
	, big_integer(std::move(other.big_integer)) // Move constructor in Vector exists
{
	// Leave other in destructible state
	other.sign = 1;
}

// ====================================== Operators ====================================
// Copy assignment operator
BigInteger& BigInteger::operator=(const BigInteger& other) {
	if (this != &other) {
		sign = other.sign;
		big_integer = other.big_integer;
	}
	return *this;
}

// Move assignment operator
BigInteger& BigInteger::operator=(BigInteger&& other) noexcept {
	if (this != &other) {
		sign = other.sign;
		big_integer = std::move(other.big_integer);
	}
	return *this;
}

//// Bitwise AND
//BigInteger BigInteger::operator&(const BigInteger& other) const {
//	BigInteger result;
//	result.big_integer = big_integer & other.big_integer;
//	result.sign = 1; // Bitwise AND is unsigned
//	return result;
//}
//
//// Bitwise shift right (division by shift*2)
//BigInteger& BigInteger::operator>>=(int shift) {
//	BigInteger divisor = BigInteger(1);
//	for (int i = 0; i < shift; ++i) {
//		divisor *= BigInteger(2);
//	}
//
//	*this /= divisor;
//	return *this;
//}
//
//// Bitwise shift left (multiplication by shift*2)
//BigInteger& BigInteger::operator<<=(int shift) {
//	BigInteger multiplier = BigInteger(1);
//	for (int i = 0; i < shift; ++i) {
//		multiplier *= BigInteger(2);
//	}
//	*this *= multiplier;
//	return *this;
//}

// ==================================== Comparators ===================================
bool BigInteger::is_equal(const BigInteger& other) const {
	bool this_is_zero = (big_integer.get_size() == 1 && big_integer[0] == 0);
	bool other_is_zero = (other.big_integer.get_size() == 1 && other.big_integer[0] == 0);
	
	if (this_is_zero && other_is_zero) {
		return true;
	}
	return sign == other.sign && big_integer == other.big_integer;
}

bool BigInteger::is_less(const BigInteger& other) const {
	bool this_is_zero = (big_integer.get_size() == 1 && big_integer[0] == 0);
	bool other_is_zero = (other.big_integer.get_size() == 1 && other.big_integer[0] == 0);

	if (this_is_zero && other_is_zero) {
		return false;
	}

	if (sign == other.sign) {
		int comparison_result = 0;
		if (big_integer.get_size() < other.big_integer.get_size()) {
			comparison_result = -1;
		}
		else if (big_integer.get_size() > other.big_integer.get_size()) {
			comparison_result = 1;
		}
		else {
			// Sizes are equal, compare chunk by chunk from MSB
			for (int64_t i = static_cast<int64_t>(big_integer.get_size()) - 1; i >= 0; --i) {
				if (big_integer[i] < other.big_integer[i]) {
					comparison_result = -1;
					break;
				}
				if (big_integer[i] > other.big_integer[i]) {
					comparison_result = 1;
					break;
				}
			}
		}

		// |*this| < |other|
		if (sign == 1) { 
			return comparison_result == -1; 
		}
		// | -*this | < | -other | => -*this > -other
		return comparison_result == 1;
	}
	if (sign == -1 && other.sign == 1) {
		return true;
	}
	if (sign == 1 && other.sign == -1) {
		return false;
	}
	return false;
}

// =================================== Arithmetics ==================================
BigInteger BigInteger::operator+() const {
	BigInteger result = *this;
	result.sign = 1;
	return result;
}

BigInteger& BigInteger::operator+=(const BigInteger& other) {
	int64_t carry = 0;

	if (sign == other.sign) {
		uint64_t maxsize = std::max(big_integer.get_size(), other.big_integer.get_size());
		Vector result(maxsize + 1);  // Allocate space for possible carry
		for (uint64_t i = 0; i < maxsize; ++i) {
			int64_t this_digit = (i < big_integer.get_size()) ? big_integer[i] : 0;
			int64_t other_digit = (i < other.big_integer.get_size()) ? other.big_integer[i] : 0;

			int64_t sum = this_digit + other_digit + carry;

			result[i] = static_cast<uint32_t>(sum % 1000000000);
			carry = sum / 1000000000;
		}
		if (carry > 0) {
			result[maxsize] = static_cast<uint32_t>(carry);
			result.size = maxsize + 1;
		}
		else {
			result.size = maxsize;
		}

		big_integer = std::move(result);

	}
	else {
		BigInteger this_abs = *this;
		BigInteger other_abs = other;
		this_abs.sign = 1;
		other_abs.sign = 1;

		if (this_abs.is_less(other_abs)) {
			sign = other.sign;
			uint64_t maxsize = other.big_integer.get_size();
			Vector result(maxsize);

			for (uint64_t i = 0; i < maxsize; ++i) {
				int64_t this_digit = (i < big_integer.get_size()) ? big_integer[i] : 0;
				int64_t sub = static_cast<int64_t>(other.big_integer[i]) - this_digit - carry;

				if (sub < 0) {
					sub += 1000000000;
					carry = 1;
				}
				else {
					carry = 0;
				}
				result[i] = static_cast<uint32_t>(sub);
			}

			result.size = maxsize;

			big_integer = std::move(result);
		}
		else {
			uint64_t maxsize = big_integer.get_size();
			for (uint64_t i = 0; i < maxsize; ++i) {
				int64_t other_digit = (i < other.big_integer.get_size()) ? other.big_integer[i] : 0;
				int64_t sub = static_cast<int64_t>(big_integer[i]) - other_digit - carry;

				if (sub < 0) {
					sub += 1000000000;
					carry = 1;
				}
				else {
					carry = 0;
				}
				big_integer[i] = static_cast<uint32_t>(sub);
			}
		}

		remove_leading_zeros();
		if (big_integer.get_size() == 1 && big_integer[0] == 0) {
			sign = 1; 
		}
	}

	return *this;
}

BigInteger BigInteger::operator+(const BigInteger& other) const {
	BigInteger result = *this;
	result += other;
	return result;
}

BigInteger BigInteger::operator+(int other) const {
	return *this + BigInteger(other);
}

BigInteger operator+(int lhs, const BigInteger& rhs) {  
   return BigInteger(lhs) + rhs;  
}

// Prefix increment
BigInteger& BigInteger::operator++() {
	*this += BigInteger(1);
	return *this;
}

// Postfix increment
BigInteger BigInteger::operator++(int) {
	// Save the current state
	BigInteger temp = *this;
	*this += BigInteger(1);
	return temp;
}

BigInteger BigInteger::operator-() const {
	BigInteger result = *this;
	
	if (result.is_equal(BigInteger(0))) {
		result.sign = 1;
	}
	else {
		result.sign *= -1;
	}

	return result;
}

BigInteger& BigInteger::operator-=(const BigInteger& other) {
	return (*this += -other);
}

BigInteger BigInteger::operator-(const BigInteger& other) const {
	BigInteger result = *this;
	result -= other;
	return result;
}

// Prefix decrement
BigInteger& BigInteger::operator--() {
	*this -= BigInteger(1);
	return *this;
}

// Postfix decrement
BigInteger BigInteger::operator--(int) {
	BigInteger temp = *this;
	*this -= BigInteger(1);
	return temp;
}

BigInteger& BigInteger::operator*=(const BigInteger& other) {
	BigInteger result;
	uint64_t maxsize = big_integer.get_size() + other.big_integer.get_size();
	result.sign = static_cast<signed char>(sign * other.sign);
	result.big_integer = Vector(maxsize);

	for (uint64_t i = 0; i < big_integer.get_size(); ++i) {
		int64_t carry = 0;
		for (uint64_t j = 0; j < other.big_integer.get_size(); ++j) {
			int64_t product = static_cast<int64_t>(big_integer[i]) * other.big_integer[j] + result.big_integer[i + j] + carry;
			result.big_integer[i + j] = static_cast<uint32_t>(product % 1000000000);
			carry = product / 1000000000;
		}
		result.big_integer[i + other.big_integer.get_size()] += static_cast<uint32_t>(carry);
	}

	result.big_integer.size = maxsize;

	result.remove_leading_zeros();
	*this = std::move(result);
	return *this;
}

BigInteger BigInteger::operator*(const BigInteger& other) const {
	BigInteger result = *this;
	result *= other;
	return result;
}

BigInteger BigInteger::extract_subvector(int64_t start, int64_t length) {
	if (start < 0 || length <= 0 || start >= big_integer.get_size()) {
		throw std::out_of_range("");
	}

	int64_t end = std::min(start + length, static_cast<int64_t>(big_integer.get_size()));
	BigInteger result;
	result.big_integer = Vector(end - start);

	for (int64_t i = start; i < end; ++i) {
		result.big_integer[i - start] = big_integer[i];
	}

	result.sign = 1;
	result.remove_leading_zeros();
	return result;
}

void BigInteger::subtract_subvector_keep_size(int64_t start, const BigInteger& subvector) {
	if (start < 0 || start >= big_integer.get_size()) {
		throw std::out_of_range("");
	}

	const uint64_t BASE = 1000000000ULL;
	int64_t carry = 0;

	for (int64_t i = 0; i < subvector.big_integer.get_size(); ++i) {
		if (start + i >= big_integer.get_size()) {
			throw std::out_of_range("");
		}

		int64_t sub = static_cast<int64_t>(big_integer[start + i]) - subvector.big_integer[i] - carry;
		if (sub < 0) {
			sub += BASE;
			carry = 1;
		}
		else {
			carry = 0;
		}
		big_integer[start + i] = static_cast<uint32_t>(sub);
	}

	// Propagate carry
	for (int64_t i = start + static_cast<int64_t>(subvector.big_integer.get_size()); carry > 0 && i < static_cast<int64_t>(big_integer.get_size()); ++i) {
		int64_t sub = static_cast<int64_t>(big_integer[i]) - carry;
		if (sub < 0) {
			sub += BASE;
			carry = 1;
		}
		else {
			carry = 0;
		}
		big_integer[i] = static_cast<uint32_t>(sub);
	}

	// No remove_leading_zeros() here. Keep the size of the dividend U during iteration in operator/=
}

void BigInteger::subtract_subvector(int64_t start, const BigInteger& subvector) {
	subtract_subvector_keep_size(start, subvector);
	remove_leading_zeros();
}

BigInteger& BigInteger::operator/=(const BigInteger& other) {
	if (other.is_equal(BigInteger(0))) {
		normalize();
		throw std::invalid_argument("");
	}

	BigInteger U = *this; // Dividend abs copy
	BigInteger V = other; // Divisor abs copy
	U.sign = 1;
	V.sign = 1;

	if (U.is_less(V)) {
		*this = BigInteger(0);
		return *this;
	}

	const int BASE = 1000000000ULL;

	// ==================================================== Optimized long division ============================================================
	// Check if the divisor is a single-digit
	if (other.big_integer.get_size() == 1) {
		uint32_t divisor_digit = other.big_integer[0];
		int64_t divisor_sign = static_cast<unsigned char>(other.sign);

		sign = static_cast<signed char>(sign * divisor_sign);
		int64_t carry = 0; // Remainder from the previous higher-order chunk division

		// Loop from MSB down to LSB of dividend
		for (int64_t i = static_cast<int64_t>(big_integer.get_size()) - 1; i >= 0; --i) {
			// current_dividend = (remainder_from_prev_chunk * BASE) + brought_down_dividend_chunk
			int64_t current = carry * BASE + big_integer[i];
			big_integer[i] = static_cast<uint32_t>(current / divisor_digit); // Current quotient chunk
			carry = current % divisor_digit; // Remainder is to be carried to the next lower-order chunk
		}
		// After the loop carry is the final remainder of the entire division (used in mod operator)
		remove_leading_zeros(); // Remove leading zeros or normalise to a single positive zero
		return *this;
	}

	int result_sign = sign * other.sign;

	// ======================================================= Long Division: Knuth's Algorithm D ====================================================================
	// 
	// The long division algorithm for large numbers, Knuth's Algorithm D from "The Art of Computer Programming, Volume 2"
	// 
	// The algorithm processes the dividend from MSB to LSB (BigInteger starts from LSB) calculating one chunk of the quotient
	// at a time.
	// 1. D1. Normalisation. Make Most Significant Chunk (i. e. MSB) of the divisor large.
	//    For this, multiply both U and V by a scaling factor d (handle potential carry that might add a new MSB to U).
	//    It is chosen so that the MSB of V becomes large enough (d * BASE).
	//    This step makes the calculation of the quotient digit more accurate
	// 
	// 2. D2. Initialization. Create Vector for the quotient. When iterating through quotient, 
	//    U will change and turn into a remainder
	// 
	// 3. D3-D7. Main Loop. Iterate for each quotient digit. Run through Vector quotient from MBS to LSB.
	//						3.1) D3. Calculate Quotient Digit. I work with current leading digits of the (remaining) U
	//						and the leading digits of V_norm (already normalized V)
	//						3.2) When current MSB of U isn't enough to be divided by V_norm's current MSB, bring down the next U's MSB chunk
	//						(of lower significance) (in the book: u_i, i in [n, 0])
	//            
	//						4.1) D4. Multiply and Subtract. Multiply current estimated quotient by the divisor V_norm
	//						4.2) Subtract the product from the current MSB of U
	//            
	//						5.1) D5. Check Remainder. If the result of the subtraction in D4 is negative, estimates quotient was too large
	//						5.2) Decrement quotient by 1, add V_norm back to the U (undo subtraction)
	// 
	//						Repeat D4 and D5 until the remainder is non-negative
	//  
	//						6) D6. Store quotient digit
	// 
	//						7) D7. Consider the next chunk of U
	//  
	// 8. D8. Denormalization. The remainder at the end of the division if the remainder of U_norm by V_norm.
	// To get the original remainder (U/V), divide the remainder_norm by the scaling factor d (from D1. Normalization).
	// The quotient itself is correct and doesn't need denormalization
	// ======================================================================================================================================

	// ================================================== D1. Normalize V_abs so its MSB is large =======================================
	uint32_t scale_factor = BASE / (V.big_integer.back() + 1);
	// Scale factor is at least 1
	if (scale_factor == 0) {
		scale_factor = 1;
	} 

	if (scale_factor > 1) {
		U *= BigInteger(static_cast<unsigned int>(scale_factor));
		V *= BigInteger(static_cast<unsigned int>(scale_factor));
	}

	// After scaling, U and V have their sizes fixed for the iteration.
	// U and V are normalized because operator*= calls remove_leading_zeros()

	uint64_t n = V.big_integer.get_size(); 

	// Check for possibilty of division again, but now with scaled values of U and V
	if (U.big_integer.get_size() < n) {
		*this = BigInteger(0);
		return *this;
	}

	uint64_t m = U.big_integer.get_size() - n; // Number of steps for quotient digits

	// D2. Initialization
	Vector quotient_chunks(m + 1); // quotient_chunks[0] is LSB (BigInteger stores from LSB to MSB)

	// ================================================ D3. Iteration through the dividend MSB to LSB =========================================
	for (int64_t j = static_cast<int64_t>(m); j >= 0; --j) {
		// Estimate q_hat for U[j+n, j+n-1, ..., j] (for chunks of U MSB to LSB) / V 
		uint64_t u_msb_chunk = (j + n < U.big_integer.get_size() ? U.big_integer[j + n] : 0);

		if (j + n - 1 >= U.big_integer.get_size()) {
			throw std::out_of_range("operator/=: index j+n-1 out of bounds for U");
		}

		uint64_t u_next_msb_chunk = U.big_integer[j + n - 1];

		uint64_t q_hat_numerator = u_msb_chunk * BASE + u_next_msb_chunk;
		uint64_t q_hat = q_hat_numerator / V.big_integer.back(); // Current (chunk's) quotient
		uint64_t r_hat = q_hat_numerator % V.big_integer.back(); // Current (chunk's) remainder 

		if (n > 1) { // V has at least two chunks (V[n-1] and V[n-2])

			if (j + n - 2 >= U.big_integer.get_size()) {
				throw std::out_of_range("operator/=: index j+n-2 out of bounds for U (estimation of q_hat)");
			}

			uint64_t u_third_msb_chunk = U.big_integer[j + n - 2];
			uint64_t v_second_msb_chunk = V.big_integer[n - 2];

			while (q_hat >= BASE || (q_hat * v_second_msb_chunk > BASE * r_hat + u_third_msb_chunk)) {
				--q_hat;
				r_hat += V.big_integer.back();
				if (r_hat >= BASE) {
					break;
				}
			}
		}

		// n == 1. V has one chunk
		else { 
			if (q_hat >= BASE) { 
				q_hat = BASE - 1; // q_hat is a single chunk of the quotient
			}
		}

		// ============================================= D4. Multiply and subtract =============================================
		BigInteger q_hat_big_integer = BigInteger(static_cast<unsigned long long>(q_hat));
		BigInteger q_times_V_abs = V * q_hat_big_integer; // Normalization

		// Extract current part of U: U_abs[j, j+1, ..., j+n] (length is n+1)
		BigInteger u_current_segment = U.extract_subvector(j, static_cast<int64_t>(n) + 1); // Normalized

		// ============================================== D5. Check if q_hat was too large =============================================
		if (u_current_segment.is_less(q_times_V_abs)) {
			--q_hat;
			q_times_V_abs = V * BigInteger(static_cast<unsigned long long>(q_hat));
		}

		// D6. Store (current) quotient digit
		quotient_chunks[j] = static_cast<uint32_t>(q_hat); 

		// D8. Denormalization. Subtract q_times_V_abs from U at offset j using non-normalized!!! version of U
		U.subtract_subvector_keep_size(j, q_times_V_abs); 
	}

	// ================================================ Store the final quotient ===============================================
	big_integer = std::move(quotient_chunks); 
	sign = static_cast<signed char>(result_sign); 
	remove_leading_zeros(); 

	return *this;
}

BigInteger BigInteger::operator/(const BigInteger& other) const {
	BigInteger result = *this;
	result /= other;
	return result;
}

BigInteger BigInteger::operator%=(const BigInteger& other) {
	// remainder = dividend - (quotient * divisor)
	*this -= (*this / other) * other;
	remove_leading_zeros();
	return *this;
}

BigInteger BigInteger::operator%(const BigInteger& other) const {
	BigInteger result = *this;
	result -= (result / other) * other;
	result.remove_leading_zeros();
	return result;
}

// ==================================== String Constructor =================================
// Remove leading zeros in a string
void str_remove_leading_zeros(std::string& str) {
	size_t size = str.size();
	size_t first_non_zero = 0;

	while (first_non_zero < size && str[first_non_zero] == '0') {
		++first_non_zero;
	}

	if (first_non_zero == size) {
		str = "0";
	}
	else {
		str = str.substr(first_non_zero);
	}

}

// Explicit constructor from string supporting decimal and hexadecimal systems
BigInteger::BigInteger(std::string str, biginteger_base base) {
	sign = 1;
	big_integer = Vector();

	if (str.empty()) {
		throw std::invalid_argument("");
	}

	str_remove_leading_zeros(str);

	if (str[0] == '+' || str[0] == '-') {
		if (str[0] == '-') {
			sign = -1;
		}
		str = str.substr(1);
		if (str.empty()) {
			throw std::invalid_argument("");
		}
	}

	if (base == biginteger_base::dec) {
		/* Collect up to 9 digits for decimal
		(the largest 9 - digit number is max decimal value less than max value of uint32_t)*/
		
		for (int64_t i = static_cast<int64_t>(str.length()); i > 0; i -= 9) {
			if (std::isdigit(str[i - 1]) == 0) {
				throw std::invalid_argument("");
			}

			int64_t length = (i >= 9) ? 9 : i;
			int64_t start = i - length;

			uint32_t value = parse_digits(str, static_cast<int32_t>(start), length);

			big_integer.push_back(value);
		}
	}
	else if (base == biginteger_base::hex) {
		BigInteger temp(0);
		for (char c : str) {
			if (c == '+' || c == '-') {
				throw std::invalid_argument("");
			}

			int digit = 0;

			if (c >= '0' && c <= '9') {
				digit = c - '0';
			}
			else if (c >= 'A' && c <= 'F') {
				digit = c - 'A' + 10;
			}
			else if (c >= 'a' && c <= 'f') {
				digit = c - 'a' + 10;
			}
			else {
				throw std::invalid_argument("");
			}
			temp *= 16;
			temp += digit;
		}
		*this = temp;
	}
}

std::string chunk_to_string(uint32_t chunk) {
	if (chunk == 0) {
		return "0";
	}

	std::string str;
	while (chunk > 0) {
		str += static_cast<char>('0' + chunk % 10);
		chunk /= 10;
	}

	std::reverse(str.begin(), str.end());
	return str;
}

// Free functions to_string, to_hex
std::string to_string(const BigInteger& integer) {
	if (integer.is_equal(BigInteger(0))) {
		return "0";
	}

	std::string result;

	if (integer.get_sign() < 0) {
		result = "-";
	}

	BigInteger temp = integer.get_sign() < 0 ? -integer : integer;

	VectorStr chunks;

	while (BigInteger(0).is_less(temp)) {
		BigInteger chunk_value = temp % BigInteger(1000000000);
		uint32_t chunk = chunk_value.get_integer()[0]; // Direct access to the chunk
		chunks.push_back(chunk_to_string(chunk));
		temp /= BigInteger(1000000000);
	}

	int64_t size_chunks = static_cast<int64_t>(chunks.get_size());

	for (int64_t i = size_chunks - 1; i >= 0; --i) {
		std::string str_chunk = chunks[i];
		if (i != (size_chunks - 1)) {
			// Pad with leading zeros to ensure 9 digits in each chunk except the most significant
			str_chunk.insert(0, std::string(9 - str_chunk.size(), '0'));
		}
		result += str_chunk;
	}

	return (result.empty() || result == "-") ? "0" : result;
}

std::string to_hex(const BigInteger & integer) {
	if (integer.is_equal(BigInteger(0))) {
		return "0";
	}
	
	const char hex_chars[] = "0123456789ABCDEF";
	std::string result;

	BigInteger temp = +integer;

	while (BigInteger(0).is_less(temp)) {
		BigInteger remainder = temp % BigInteger(16); 
		uint32_t digit = 0;

		if (!(remainder.get_integer().size == 0)) {
			digit = remainder.get_integer()[0]; // Get least significant chunk
		}

		result.push_back(hex_chars[digit]); // Digit should be in range [0, 15]
		temp /= BigInteger(16); 
	}

	if (integer.get_sign() < 0) {
		result.push_back('-');
	}

	std::reverse(result.begin(), result.end());

	return (result.empty() || result == "-") ? "0" : result;
}

// ===================================== Getters ===================================
signed char BigInteger::get_sign() const {
	return sign;
}

Vector BigInteger::get_integer() const {
	return big_integer;
}
