//
// Created by dustyn on 11/27/26.
//
#define BOOST_TEST_MODULE CipherTest

#include <boost/test/unit_test.hpp>

#include "../ciphers/Caesar.h"
#include "../ciphers/Cipher.h"
#include "../parsing/CipherFileParser.h"

BOOST_AUTO_TEST_CASE(test_caesar_cipher) {

    Parser parser {"../examples/CaesarCipher1"};
    parser.parse();

    std::vector<std::unique_ptr<Cipher>> ciphers;

    parser.extractCiphers(ciphers);

    BOOST_ASSERT(ciphers[0].get()->getCipherType() == CipherType::CAESAR);
    BOOST_ASSERT(ciphers[0].get()->getKey().cipherType == CipherType::CAESAR);
    BOOST_ASSERT(ciphers[0].get()->getKey().key_material.value()[0] == 10);
    BOOST_ASSERT(ciphers[0].get()->getExtras() == CipherExtras::EVERY_OTHER);

}

BOOST_AUTO_TEST_CASE(test_caesar_cipher_columnar_trans) {

    Parser parser {"../examples/CaesarColumnarTransposition1"};
    parser.parse();

    std::vector<std::unique_ptr<Cipher>> ciphers;

    parser.extractCiphers(ciphers);

    BOOST_ASSERT(ciphers[0].get()->getCipherType() == CipherType::CAESAR);
    BOOST_ASSERT(ciphers[0].get()->getKey().cipherType == CipherType::CAESAR);
    BOOST_ASSERT(ciphers[0].get()->getKey().key_material.value()[0] == 19);
    BOOST_ASSERT(ciphers[0].get()->getExtras() == CipherExtras::CUSTOM_COLUMNAR_TRANSPOSITION);
    BOOST_ASSERT(ciphers[0].get()->getKey().transposition_order.has_value());
    BOOST_ASSERT(ciphers[0].get()->getKey().transposition_order.value().size() == 5);
    BOOST_ASSERT(ciphers[0].get()->getKey().transposition_order.value()[0] = 2);
    BOOST_ASSERT(ciphers[0].get()->getKey().transposition_order.value()[1] = 5);
    BOOST_ASSERT(ciphers[0].get()->getKey().transposition_order.value()[2] = 3);
    BOOST_ASSERT(ciphers[0].get()->getKey().transposition_order.value()[3] = 1);
    BOOST_ASSERT(ciphers[0].get()->getKey().transposition_order.value()[4] = 4);


}


BOOST_AUTO_TEST_CASE(one_time_pad_test) {
    Parser parser {"../examples/OneTimePad1"};
    parser.parse();

    std::vector<std::unique_ptr<Cipher>> ciphers;

    parser.extractCiphers(ciphers);

    BOOST_ASSERT(ciphers[0].get()->getCipherType() == CipherType::ONE_TIME_PAD);
    BOOST_ASSERT(ciphers[0].get()->getKey().cipherType == CipherType::ONE_TIME_PAD);
    BOOST_ASSERT(ciphers[0].get()->getKey().key_material.value().size() == 11);
    BOOST_ASSERT(ciphers[0].get()->getKey().key_material.value()[0] == 11);
    BOOST_ASSERT(ciphers[0].get()->getKey().key_material.value()[1] == 5);
    BOOST_ASSERT(ciphers[0].get()->getKey().key_material.value()[2] == 14);
    BOOST_ASSERT(ciphers[0].get()->getKey().key_material.value()[3] == 28);
    BOOST_ASSERT(ciphers[0].get()->getKey().key_material.value()[4] == 31);
    BOOST_ASSERT(ciphers[0].get()->getKey().key_material.value()[5] == 8);
    BOOST_ASSERT(ciphers[0].get()->getKey().key_material.value()[6] == 15);
    BOOST_ASSERT(ciphers[0].get()->getKey().key_material.value()[7] == 27);
    BOOST_ASSERT(ciphers[0].get()->getKey().key_material.value()[8] == 21);
    BOOST_ASSERT(ciphers[0].get()->getKey().key_material.value()[9] == 11);
    BOOST_ASSERT(ciphers[0].get()->getKey().key_material.value()[10] == 15);
    BOOST_ASSERT(ciphers[0].get()->getExtras() == CipherExtras::NO_EXTRAS);

}

BOOST_AUTO_TEST_CASE(simple_sub_test) {

    Parser parser {"../examples/SimpleSubstitution1"};
    parser.parse();

    std::vector<std::unique_ptr<Cipher>> ciphers;

    parser.extractCiphers(ciphers);

    BOOST_ASSERT(ciphers[0].get()->getCipherType() == CipherType::SIMPLE_SUBSTITUTION);
    BOOST_ASSERT(ciphers[0].get()->getKey().cipherType == CipherType::SIMPLE_SUBSTITUTION);
    BOOST_ASSERT(!ciphers[0].get()->getKey().key_material.has_value());
    BOOST_ASSERT(ciphers[0].get()->getExtras() == CipherExtras::EVERY_THIRD);
    BOOST_ASSERT(ciphers[0].get()->getKey().substitution_key.has_value());
    std::cout << ciphers[0].get()->getKey().substitution_key.value() << std::endl;
    BOOST_ASSERT(ciphers[0].get()->getKey().substitution_key.value() == " !?0123456789ABCDEFGHIJKLM_NOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz");

}

BOOST_AUTO_TEST_CASE(vigenere_test) {

    Parser parser {"../examples/VigenereCipher1"};
    parser.parse();

    std::vector<std::unique_ptr<Cipher>> ciphers;

    parser.extractCiphers(ciphers);

    BOOST_ASSERT(ciphers[0].get()->getCipherType() == CipherType::VIGENERE);
    BOOST_ASSERT(ciphers[0].get()->getKey().cipherType == CipherType::VIGENERE);
    BOOST_ASSERT(ciphers[0].get()->getKey().key_material.has_value());
    BOOST_ASSERT(ciphers[0].get()->getExtras() == CipherExtras::CUSTOM_COLUMNAR_TRANSPOSITION);
    BOOST_ASSERT(ciphers[0].get()->getKey().transposition_order.has_value());
    BOOST_ASSERT(ciphers[0].get()->getKey().transposition_order.value()[0] = 2);
    BOOST_ASSERT(ciphers[0].get()->getKey().transposition_order.value()[1] = 3);
    BOOST_ASSERT(ciphers[0].get()->getKey().transposition_order.value()[2] = 1);
}

BOOST_AUTO_TEST_CASE(multi_cipher_test) {
    Parser parser {"../examples/StackedCipher1"};
    parser.parse();

    std::vector<std::unique_ptr<Cipher>> ciphers;

    parser.extractCiphers(ciphers);

    BOOST_ASSERT(ciphers.size() == 4);

    BOOST_ASSERT(ciphers[0].get()->getCipherType() == CipherType::SIMPLE_SUBSTITUTION);
    BOOST_ASSERT(ciphers[0].get()->getKey().cipherType == CipherType::SIMPLE_SUBSTITUTION);
    BOOST_ASSERT(!ciphers[0].get()->getKey().key_material.has_value());
    BOOST_ASSERT(ciphers[0].get()->getExtras() == CipherExtras::EVERY_OTHER);
    BOOST_ASSERT(ciphers[0].get()->getKey().substitution_key.has_value());
    BOOST_ASSERT(ciphers[0].get()->getKey().substitution_key.value() == " !?0123456789ABCDEFGHIJKLMNOPQRST_UVWXYZabcdefghijklmnopqrstuvwxyz");

    BOOST_ASSERT(ciphers[1].get()->getCipherType() == CipherType::CAESAR);
    BOOST_ASSERT(ciphers[1].get()->getKey().cipherType == CipherType::CAESAR);
    BOOST_ASSERT(ciphers[1].get()->getKey().key_material.value()[0] == 10);
    BOOST_ASSERT(ciphers[1].get()->getExtras() == CipherExtras::CUSTOM_ROW_TRANSPOSITION);

    BOOST_ASSERT(ciphers[1].get()->getKey().transposition_order.value()[0] = 4);
    BOOST_ASSERT(ciphers[1].get()->getKey().transposition_order.value()[1] = 1);
    BOOST_ASSERT(ciphers[1].get()->getKey().transposition_order.value()[2] = 3);
    BOOST_ASSERT(ciphers[1].get()->getKey().transposition_order.value()[3] = 2);
    BOOST_ASSERT(ciphers[1].get()->getKey().transposition_order.value()[4] = 5);

    BOOST_ASSERT(ciphers[2].get()->getCipherType() == CipherType::SIMPLE_SUBSTITUTION);
    BOOST_ASSERT(ciphers[2].get()->getKey().cipherType == CipherType::SIMPLE_SUBSTITUTION);
    BOOST_ASSERT(!ciphers[2].get()->getKey().key_material.has_value());
    BOOST_ASSERT(ciphers[2].get()->getExtras() == CipherExtras::CUSTOM_COLUMNAR_TRANSPOSITION);
    BOOST_ASSERT(ciphers[2].get()->getKey().substitution_key.has_value());
    std::cout << ciphers[2].get()->getKey().substitution_key.value() << std::endl;
    BOOST_ASSERT(ciphers[2].get()->getKey().substitution_key.value() == " !?0123456789ABCDEFGHIJ_KLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz");

    BOOST_ASSERT(ciphers[3].get()->getCipherType() == CipherType::ONE_TIME_PAD);
    BOOST_ASSERT(ciphers[3].get()->getKey().cipherType == CipherType::ONE_TIME_PAD);
    BOOST_ASSERT(ciphers[3].get()->getKey().key_material.has_value());
    BOOST_ASSERT(ciphers[3].get()->getExtras() == CipherExtras::NO_EXTRAS);
    BOOST_ASSERT(!ciphers[3].get()->getKey().substitution_key.has_value());



}