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
    std::cout << "INPUT: " << input << std::endl;
    std::cout << "OUTPUT: " << output << std::endl;
    BOOST_ASSERT(output == input);
}

BOOST_AUTO_TEST_CASE(test_caesar_cipher_encryption2) {
    Parser parser{"../examples/CaesarCipher2"};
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
    trimTrailingUnderscores(output);
    BOOST_ASSERT(input == output);
}


BOOST_AUTO_TEST_CASE(test_caesar_cipher_with_columnar_transposition) {
    Parser parser{"../examples/CaesarColumnarTransposition1"};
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
    trimTrailingUnderscores(output);
    BOOST_ASSERT(input == output);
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

    std::string input = "Hello! This is a test to encrypt a longer message";

    auto cipher = ciphers[0].get();
    std::string output = cipher->encrypt(input);

    BOOST_ASSERT(output != input);
    std::cout << "test_simple_sub_cipher: output is : " << output << std::endl;
    output = cipher->decrypt(output);
    std::cout << "test_simple_sub_cipher: decryption output is : " << output << std::endl;
    BOOST_ASSERT(output == input);
}

BOOST_AUTO_TEST_CASE(test_vigenere_cipher) {
    Parser parser{"../examples/VigenereCipher1"};
    parser.parse();

    std::vector<std::unique_ptr<Cipher> > ciphers;

    parser.extractCiphers(ciphers);

    std::string input = "Hello this is tweety bird actual I am located at grid 15_2 do you copy";

    auto cipher = ciphers[0].get();
    std::string output = cipher->encrypt(input);

    BOOST_ASSERT(output != input);
    std::cout << "test_vigenere_cipher: output is : " << output << std::endl;
    output = cipher->decrypt(output);
    std::cout << "test_vigenere_cipher: decryption output is : " << output << std::endl;
    BOOST_ASSERT(output == input);
}


BOOST_AUTO_TEST_CASE(test_vigenere_cipher2) {
    Parser parser{"../examples/VigenereCipher2"};
    parser.parse();

    std::vector<std::unique_ptr<Cipher> > ciphers;

    parser.extractCiphers(ciphers);

    std::string input = "Hello this is tweety bird actual I am located at grid 15_2 do you copy";

    auto cipher = ciphers[0].get();
    std::string output = cipher->encrypt(input);

    BOOST_ASSERT(output != input);
    std::cout << "test_vigenere_cipher: output is : " << output << std::endl;
    output = cipher->decrypt(output);
    std::cout << "test_vigenere_cipher: decryption output is : " << output << std::endl;
    BOOST_ASSERT(output == input);
}
BOOST_AUTO_TEST_CASE(test_simple_sub_cipher2) {
    Parser parser{"../examples/SimpleSubstitution2"};
    parser.parse();

    std::vector<std::unique_ptr<Cipher> > ciphers;

    parser.extractCiphers(ciphers);

    std::string input = "Hello!";

    auto cipher = ciphers[0].get();
    std::string output = cipher->encrypt(input);

    BOOST_ASSERT(output != input);
    std::cout << "test_simple_sub_cipher2: output is : " << output << std::endl;
    output = cipher->decrypt(output);
    std::cout << "test_simple_sub_cipher2: decryption output is : " << output << std::endl;
    trimTrailingUnderscores(output);
    BOOST_ASSERT(output == input);
}

BOOST_AUTO_TEST_CASE(test_multi_cipher) {
    Parser parser{"../examples/StackedCipher1"};
    parser.parse();

    std::vector<std::unique_ptr<Cipher> > ciphers;

    parser.extractCiphers(ciphers);
    std::string original = "Hello this is a long message! It is encrypted with 4 different cipherws and 3 different cipher extra options!";
    std::string input = "Hello this is a long message! It is encrypted with 4 different cipherws and 3 different cipher extra options!";

    for (const auto &i: ciphers) {
        std::cout << "ENCRYPT" << std::endl;
        const auto cipher = i.get();
        input = cipher->encrypt(input);
    }

    BOOST_ASSERT(input != original);
    std::cout << "test_simple_sub_cipher: output is : " << input << std::endl;

    for (int64_t i = ciphers.size() - 1; i >= 0; i--) {
        std::cout << "DECRYPT" << std::endl;
        auto cipher = ciphers[i].get();
        input = cipher->decrypt(input);
    }
    trimTrailingUnderscores(input);
    std::cout << "test_simple_sub_cipher: decryption output is : " << input << std::endl;
    BOOST_ASSERT(input == original);
}

BOOST_AUTO_TEST_CASE(test_multi_cipher2) {
    Parser parser{"../examples/StackedCipher2"};
    parser.parse();

    std::vector<std::unique_ptr<Cipher> > ciphers;

    parser.extractCiphers(ciphers);
    std::string original = "Hello this is a long message! It is encrypted with 3 different ciphers and 3 different cipher extra options!";
    std::string input = "Hello this is a long message! It is encrypted with 3 different ciphers and 3 different cipher extra options!";

    for (const auto &i: ciphers) {
        std::cout << "ENCRYPT" << std::endl;
        const auto cipher = i.get();
        input = cipher->encrypt(input);
    }

    BOOST_ASSERT(input != original);
    std::cout << "test_multi_cipher2: output is : " << input << std::endl;

    for (int64_t i = ciphers.size() - 1; i >= 0; i--) {
        std::cout << "DECRYPT" << std::endl;
        auto cipher = ciphers[i].get();
        input = cipher->decrypt(input);
    }

    std::cout << "test_multi_cipher2: decryption output is : " << input << std::endl;
    BOOST_ASSERT(input == original);
}
