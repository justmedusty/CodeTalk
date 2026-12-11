//
// Created by dustyn on 12/10/26.
//

#include <boost/test/unit_test.hpp>

#include "../ciphers/Caesar.h"
#include "../ciphers/Cipher.h"
#include "../parsing/CipherFileParser.h"
#define BOOST_TEST_MODULE GemeratonHelperFunctionsTest

#include <boost/test/unit_test.hpp>

#include "../ciphers/Caesar.h"
#include "../ciphers/Cipher.h"
#include "../cli/KeyGenerator.h"
#include "../parsing/CipherFileParser.h"

BOOST_AUTO_TEST_CASE(test_simple_sub_keygen) {
    KeyGenerator keygen{KeyGenerator::SIMPLE_SUBSTITUTION_KEY};

    //Length is not used for simple sub since it is a fixed length key but the function still expects a length since it may handle keys that do require a length
    auto key = keygen.generateKey(0);
    bool isValid = true;
    for (const auto &c: key) {
        if (Cipher::getCharacterPosition(&c) == RETURN_CODES::NOT_FOUND) {
            isValid = false;
        }
    }

    std::cout << "GENERATED SIMPLE SUB KEY : " << key << std::endl;

    BOOST_ASSERT(isValid);
}

BOOST_AUTO_TEST_CASE(test_simple_sub_keygen2) {
    KeyGenerator keygen{KeyGenerator::SIMPLE_SUBSTITUTION_KEY};

    //Length is not used for simple sub since it is a fixed length key but the function still expects a length since it may handle keys that do require a length
    auto key = keygen.generateKey(0);
    bool isValid = true;
    for (size_t i = 0; i < key.length(); i++) {
        for (size_t j = i + 1; j < key.length(); j++) {
            if (key[i] == key[j]) {
                isValid = false;
            }
        }
    }

    std::cout << "GENERATED SIMPLE SUB KEY : " << key << std::endl;

    BOOST_ASSERT(isValid);
}

BOOST_AUTO_TEST_CASE(test_vigenere_keygen) {
    KeyGenerator keygen{KeyGenerator::VIGENERE_KEY};

    auto key = keygen.generateKey(100);
    bool isValid = true;
    for (const auto &c: key) {
        if (Cipher::getCharacterPosition(&c) == RETURN_CODES::NOT_FOUND) {
            isValid = false;
            std::cout << "GENERATED VIGENERE KEY : " << c << std::endl;
        }
    }


    std::cout << "GENERATED VIGENERE KEY : " << key << std::endl;
    BOOST_ASSERT(key.length() == 100);
    BOOST_ASSERT(isValid);
}

BOOST_AUTO_TEST_CASE(test_otp_keygen) {
    KeyGenerator keygen{KeyGenerator::ONE_TIME_PAD_KEY};

    auto key = keygen.generateKey(500);

    std::cout << "GENERATED OTP KEY : " << key << std::endl;
    BOOST_ASSERT(key.length() > 500); //500 is the length of shift values but the actual number of chars will be much greater
}

BOOST_AUTO_TEST_CASE(test_otp_keygen2) {
    KeyGenerator keygen{KeyGenerator::ONE_TIME_PAD_KEY};

    auto key = keygen.generateKey(50);

    std::cout << "GENERATED OTP KEY : " << key << std::endl;
    uint64_t seen = 0;
    for (uint64_t i = 0; i < key.length(); i++) {
        std::string key_value = key.substr(i,key.find('-',i ) - i);

        const std::int32_t converted = std::stoi(key_value);

        std::cout << "KEY CHUNK " << key_value << ": " << converted << std::endl;
        BOOST_ASSERT(converted > 0);
        BOOST_ASSERT((converted < CHARACTER_MAP_LENGTH));

        seen++;

        i = key.find('-',i);

        if (seen == 50) {
            break;
        }
    }

}
