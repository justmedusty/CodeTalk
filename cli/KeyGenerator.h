//
// Created by dustyn on 12/9/26.
//

#ifndef CODETALK_KEYGENERATOR_H
#define CODETALK_KEYGENERATOR_H
#include <cstdint>
#include <string>
#include <vector>

class KeyGenerator {
public:
    enum KeyType {
        ONE_TIME_PAD_KEY,
        VIGENERE_KEY,
        SIMPLE_SUBSTITUTION_KEY,
    };

    explicit KeyGenerator(const KeyType type) {
        this->type = type;
    };


    std::string generateKey(std::uint64_t length);

    [[nodiscard]] KeyType getType() const {
        return this->type;
    }

private:
    KeyType type;

    static std::vector<std::uint8_t> generateRawValueVector(std::uint64_t length);

    static std::string generateOTPKey(std::uint64_t length);

    static std::string generateVigenereKey(std::uint64_t length);

    static std::string generateSimpleSubstitutionKey();

    std::string key;
};
#endif //CODETALK_KEYGENERATOR_H
