#include <iostream>
#include <fstream>
#include <string>
#include <sstream> // For std::stringstream (for parsing the key file line)

#include "vector.hpp"
#include "biginteger.hpp"

// Formula for decoding: (base^exponent) % modulus
// Perform the RSA algorithm's modular exponentiation by squaring
// The base is the encrypted message, the exponent is the private key, the modulus is another element of the RSA key pair
BigInteger RSA_algorithm(BigInteger base, BigInteger exponent, const BigInteger& modulus) {
    BigInteger result(1);
    BigInteger zero(0);
    BigInteger two(2);

    if (exponent.is_equal(zero)) {
        return result;
    }

    base %= modulus;

    while (exponent > zero) {
        // Exponent is odd 
        if (exponent % two != zero) { 
            result =  result * base;
            result %= modulus;
        }

        exponent /= two;

        if (exponent > zero) {
            base = base * base;
            base %= modulus;
        }
    }
    return result;
}

int main(int argc, char* argv[]) {
    std::string key_file_path = argv[1];
    std::string msg_file_path = argv[2];

    BigInteger modulus;
    BigInteger exponent;

    // ================================================== Parse the key file ===============================================
    std::ifstream key_file_stream(key_file_path);
    std::string line;

    while (std::getline(key_file_stream, line)) {
        size_t colon_pos = line.find(':');
        std::string key_name = line.substr(0, colon_pos); // The key pair consists of modulus and exponent
        std::string value_str = line.substr(colon_pos + 2); // Skip colon and space

        if (key_name == "modulus") {
            modulus = BigInteger(value_str, biginteger_base::hex);
        }
        else if (key_name == "privateExponent") {
            exponent = BigInteger(value_str, biginteger_base::hex);
        }
    }
    key_file_stream.close();

    // ================================================== Parse the message file ============================================
    std::ifstream msg_file_stream(msg_file_path);

    std::string hex_str;
    std::getline(msg_file_stream, hex_str); 

    msg_file_stream.close();

    BigInteger encoded_msg(hex_str, biginteger_base::hex);

    // Perform the RSA algorithm to decode the endcoded_msg
    BigInteger decoded_msg = RSA_algorithm(encoded_msg, exponent, modulus);

    std::cout << to_hex(decoded_msg);

    return 0;
}
