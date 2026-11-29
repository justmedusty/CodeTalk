//
// Created by dustyn on 11/29/26.
//
#include <boost/test/unit_test.hpp>

#include "../ciphers/Caesar.h"
#include "../ciphers/Cipher.h"
#include "../parsing/CipherFileParser.h"

BOOST_AUTO_TEST_CASE(test_caesar_cipher_encryption) {
    Parser parser{"../examples/CaesarCipher1"};
    parser.parse();

    std::vector<std::unique_ptr<Cipher> > ciphers;

    parser.extractCiphers(ciphers);

    std::string input = "Hello!";

    auto cipher = ciphers[0].get();
    std::string output = cipher->encrypt(input);

    BOOST_ASSERT(output != input);
    std::cout << "test_caesar_cipher_encryption: output is : " << output << std::endl;
    output = cipher->decrypt(output);
    std::cout << "test_caesar_cipher_encryption: decryption output is : " << output << std::endl;
    BOOST_ASSERT(output == input);
}

BOOST_AUTO_TEST_CASE(test_one_time_pad_cipher_encryption) {
    Parser parser{"../examples/OneTimePad1"};
    parser.parse();

    std::vector<std::unique_ptr<Cipher> > ciphers;

    parser.extractCiphers(ciphers);

    std::string input = "Hello!";

    auto cipher = ciphers[0].get();
    std::string output = cipher->encrypt(input);

    BOOST_ASSERT(output != input);
    std::cout << "one_time_pad_test: output is : " << output << std::endl;
    output = cipher->decrypt(output);
    std::cout << "one_time_pad_test: decryption output is : " << output << std::endl;
    BOOST_ASSERT(output == input);
}

BOOST_AUTO_TEST_CASE(test_simple_sub_cipher) {
    Parser parser{"../examples/SimpleSubstitution1"};
    parser.parse();

    std::vector<std::unique_ptr<Cipher> > ciphers;

    parser.extractCiphers(ciphers);

    std::string input = "Hello!";

    auto cipher = ciphers[0].get();
    std::string output = cipher->encrypt(input);

    BOOST_ASSERT(output != input);
    std::cout << "test_simple_sub_cipher: output is : " << output << std::endl;
    output = cipher->decrypt(output);
    std::cout << "test_simple_sub_cipher: decryption output is : " << output << std::endl;
    BOOST_ASSERT(output == input);
}