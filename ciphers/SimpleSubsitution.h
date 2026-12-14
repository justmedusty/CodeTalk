//
// Created by dustyn on 11/28/26.
//

#ifndef CODETALK_SIMPLESUBSITUTION_H
#define CODETALK_SIMPLESUBSITUTION_H
#include "Cipher.h"
#include "CipherExtras.h"

class SimpleSubstitutionCipher : public Cipher {
public:
    SimpleSubstitutionCipher() {
        this->setCipherType(CipherType::SIMPLE_SUBSTITUTION);
        this->key = CipherKey(CipherType::SIMPLE_SUBSTITUTION);
        this->key.substitution_key = std::string(1, '_');
    }

    std::string encrypt(std::string plaintext) override {
        switch (this->getExtras()) {
            case NO_EXTRAS:
                break;
            case EVERY_OTHER:
            case EVERY_THIRD:
            case EVERY_FOURTH:
            case EVERY_FIFTH:
            case EVERY_SIXTH:
            case EVERY_SEVENTH:
                applyNullCipher(this->getExtras(), plaintext);
                break;
            case REVERSE_ROW_TRANSPOSITION:
            case ZIGZAG_ROW_TRANSPOSITION:
            case CUSTOM_ROW_TRANSPOSITION:
                applyRowTransposition(this->getExtras(), plaintext, this->key.transposition_order);
                break;
            case CUSTOM_COLUMNAR_TRANSPOSITION:
                applyColumnTransposition(this->getExtras(), plaintext, this->key.transposition_order);
                break;
            case RAIL_FENCE_TRANSPOSITION:
                emitMessage(ERROR, "Rail fence transposition: not implemented!");
                break;
        }

        std::string ciphertext = std::string(plaintext.length(), '_');
        std::cout << plaintext.length() << std::endl;
        std::cout << ciphertext.length() << std::endl;
        for (std::uint64_t i = 0; i < plaintext.length(); i++) {
            int64_t basePos = Cipher::getCharacterPosition(&plaintext[i]);
            ciphertext[i] = this->key.substitution_key.value()[basePos];
        }

        return std::move(ciphertext);
    }

    std::string decrypt(std::string &ciphertext) override {
        std::string plaintext = std::string(ciphertext.length(), '_');

        for (std::uint64_t i = 0; i < ciphertext.length(); i++) {
            std::uint64_t cipherPos = this->getCharacterPositon(ciphertext.at(i));
            plaintext[i] = CHARACTER_MAP[cipherPos];
        }

        switch (this->getExtras()) {
            case NO_EXTRAS:
                break;
            case EVERY_OTHER:
            case EVERY_THIRD:
            case EVERY_FOURTH:
            case EVERY_FIFTH:
            case EVERY_SIXTH:
            case EVERY_SEVENTH:
                removeNullCipher(this->getExtras(), plaintext);
                break;
            case REVERSE_ROW_TRANSPOSITION:
            case ZIGZAG_ROW_TRANSPOSITION:
            case CUSTOM_ROW_TRANSPOSITION:
                undoRowTransposition(this->getExtras(), plaintext, this->key.transposition_order);
                break;
            case CUSTOM_COLUMNAR_TRANSPOSITION:
                undoColumnTransposition(this->getExtras(), plaintext, this->key.transposition_order);
                break;
            case RAIL_FENCE_TRANSPOSITION:
                emitMessage(ERROR, "Rail fence transposition: not implemented!");
                break;
        }

        return std::move(plaintext);
    }

    void parseKey(std::string &key) override {
        std::string keyMap = std::string(CHARACTER_MAP_LENGTH, '_');
        std::uint64_t start = key.find("->\"") + sizeof("->\"") - 1;
        std::string substring = key.substr(start, key.length() - start - 1 /* Exclude the trailing quotation mark*/);

        if (substring.length() != CHARACTER_MAP_LENGTH) {
            emitMessage(FATAL, std::format(
                            "SimpleSubstitutionCipher::parseKey(): Invalid key length {} for key '{}'. Expected length is {} and map contents {}",
                            substring.length(), substring, CHARACTER_MAP_LENGTH, CHARACTER_MAP));
            exit(EXIT_CODES::KEY_INVALID);
        }

        for (std::uint64_t i = 0; i < CHARACTER_MAP_LENGTH; i++) {
            if (!substring.contains(CHARACTER_MAP[i])) {
                emitMessage(FATAL, std::format("SimpleSubstitutionCipher::parseKey(): Invalid character {}",
                                               CHARACTER_MAP[i]));
                exit(EXIT_CODES::KEY_INVALID);
            }
        }

        this->key.substitution_key = std::move(substring);
    }

private:
    std::uint64_t getCharacterPositon(char character) {
        if (!this->key.substitution_key.has_value()) {
            emitMessage(FATAL, "SimpleSubstitutionCipher::getCharacterPosition(): key must not be empty!");
            exit(EXIT_CODES::KEY_INVALID);
        }

        for (std::uint64_t i = 0; i < CHARACTER_MAP_LENGTH; i++) {
            if (character == this->key.substitution_key.value()[i]) {
                return i;
            }
        }

        emitMessage(FATAL, std::format(
                        "SimpleSubstitutionCipher::getCharacterPosition(): An invalid character was discovered :{}",
                        character));
        exit(EXIT_CODES::INVALID_CHARACTERS_FOUND);
    }
};
#endif //CODETALK_SIMPLESUBSITUTION_H
