//
// Created by dustyn on 12/9/26.
//

#include "KeyGenerator.h"

#include <string>

#include "CommandLineTools.h"
#include "../CodeTalk.h"
#include <random>
#include "../ciphers/Cipher.h"


std::string KeyGenerator::generateKey(std::uint64_t length) {
    switch (this->type) {
        case KeyType::VIGENERE_KEY:
            return KeyGenerator::generateVigenereKey(length);
        case KeyType::ONE_TIME_PAD_KEY:
            return KeyGenerator::generateOTPKey(length);
        case KeyType::SIMPLE_SUBSTITUTION_KEY:
            return KeyGenerator::generateSimpleSubstitutionKey();
        default:
            emitMessage(ERROR, "KeyGenerator::generateKey(): unknown key type");
            exit(EXIT_CODES::INVALID_PARAMETER);
    }
}


std::string KeyGenerator::generateOTPKey(const std::uint64_t length) {
    auto vector = KeyGenerator::generateRawValueVector(length);

    std::string key{};

    for (std::uint64_t i = 0; i < length; i++) {
        std::string key_chunk = std::to_string(vector[i]).append("-");
        key.append(key_chunk);
    }

    key.pop_back(); // pop the last - character

    return std::move(key);
}

std::string KeyGenerator::generateVigenereKey(const std::uint64_t length) {
    auto vector = KeyGenerator::generateRawValueVector(length);

    std::string key{};

    for (std::uint64_t i = 0; i < length; i++) {
        key.push_back(CHARACTER_MAP[vector[i]]);
    }

    return std::move(key);
}

std::string KeyGenerator::generateSimpleSubstitutionKey() {
    std::string key = CHARACTER_MAP_STRING;


    //fisher yates shuffle
    for (size_t i = 0; i < key.length(); i++) {
        std::random_device rd;
        std::mt19937 mt(rd());
        std::uniform_int_distribution<size_t> dist(0, key.length() - 1 - i);
        std::size_t pos = dist(mt);
        std::swap(key[i], key[pos]);
    }

    return std::move(key);
}

std::vector<std::uint8_t> KeyGenerator::generateRawValueVector(std::uint64_t length) {
    std::random_device rd;
    std::mt19937 mt(rd());
    //we generally do not want 0 values because that leaves you with the same character. SO the range is 1 to length
    std::uniform_int_distribution<size_t> dist(1, CHARACTER_MAP_LENGTH - 1);
    std::vector<std::uint8_t> vector{};

    for (std::uint64_t i = 0; i < length; i++) {
        vector.push_back(dist(mt));
    }

    return std::move(vector);
}
