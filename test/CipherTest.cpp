//
// Created by dustyn on 11/27/26.
//
#define BOOST_TEST_MODULE CipherTest

#include <boost/test/unit_test.hpp>

#include "../ciphers/Caesar.h"
#include "../ciphers/Cipher.h"
#include "../parsing/CipherFileParser.h"

BOOST_AUTO_TEST_CASE(test_caesar_cipher) {
    std::string test_string = "Hello";

    Parser parser {"../examples/CaesarCipher1"};
    parser.parse();

    std::vector<std::unique_ptr<Cipher>> ciphers;

    parser.extractCiphers(ciphers);

    BOOST_ASSERT(ciphers[0].get()->getCipherType() == CipherType::CAESAR);
    BOOST_ASSERT(ciphers[0].get()->getKey().cipherType == CipherType::CAESAR);
    BOOST_ASSERT(ciphers[0].get()->getKey().key_material.value()[0] == 10);
    BOOST_ASSERT(ciphers[0].get()->getExtras() == CipherExtras::EVERY_OTHER);

}