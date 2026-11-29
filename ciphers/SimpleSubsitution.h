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
        this->key.substitution_key = std::string(1, ' ');
    }
    std::string encrypt(std::string &plaintext) override {
        std::string ciphertext = std::string(plaintext.length(), ' ');
        std::cout << plaintext.length() << std::endl;
        std::cout << ciphertext.length() << std::endl;
        for (uint64_t i = 0; i < plaintext.length(); i++) {
            int64_t basePos = Cipher::getCharacterPosition(&plaintext[i]);
            std::cout << plaintext[i] << std::endl;
            if (basePos < 0 || basePos > CHARACTER_MAP_LENGTH) {
                std::cout << plaintext << std::endl;
                std::cout << ciphertext << std::endl;
                emitMessage(FATAL,std::format("SimpleSubstitutionCipher::encrypt(): Invalid character {}",plaintext[i]));
                exit(EXIT_CODES::KEY_INVALID);
            }

            ciphertext[i] = this->key.substitution_key.value()[basePos];
        }

        switch (this->getExtras()) {
            case NONE:
                break;
            case EVERY_OTHER:
            case EVERY_THIRD:
            case EVERY_FOURTH:
            case EVERY_FIFTH:
            case EVERY_SIXTH:
            case EVERY_SEVENTH:
                applyNullCipher(this->getExtras(), ciphertext);
                break;
            case REVERSE_TRANSPOSITION:
            case ZIGZAG_TRANSPOSITION:
            case COLUMNAR_TRANSPOSITION:
                applyTransposition(this->getExtras(), ciphertext,this->key.transposition_order);
                break;
        }

        return std::move(ciphertext);
    }

    std::string decrypt(std::string &ciphertext) override {

        switch (this->getExtras()) {
            case NONE:
                break;
            case EVERY_OTHER:
            case EVERY_THIRD:
            case EVERY_FOURTH:
            case EVERY_FIFTH:
            case EVERY_SIXTH:
            case EVERY_SEVENTH:
                removeNullCipher(this->getExtras(), ciphertext);
                break;
            case REVERSE_TRANSPOSITION:
            case ZIGZAG_TRANSPOSITION:
            case COLUMNAR_TRANSPOSITION:
                undoTransposition(this->getExtras(), ciphertext,this->key.transposition_order);
                break;
        }

        std::string plaintext = std::string(ciphertext.length(), ' ');

        for (uint64_t i = 0; i < ciphertext.length(); i++) {
            uint64_t cipherPos = this->getCharacterPositon(ciphertext.at(i));
            plaintext[i] = CHARACTER_MAP[cipherPos];
        }

        return std::move(plaintext);
    }

    void parseKey(std::string &key) override {
        std::string keyMap = std::string(CHARACTER_MAP_LENGTH, ' ');
        uint64_t start = key.find("->\"") + sizeof("->\"" ) - 1;
        std::string substring = key.substr(start, key.length() - start - 1 /* Exclude the trailing quotation mark*/);

        if (substring.length() != CHARACTER_MAP_LENGTH) {
            emitMessage(FATAL, std::format("SimpleSubstitutionCipher::parseKey(): Invalid key length {}",
                                           substring.length()));
            exit(EXIT_CODES::KEY_INVALID);
        }

        for (uint64_t i = 0; i < CHARACTER_MAP_LENGTH; i++) {
            if (!substring.contains(CHARACTER_MAP[i])) {
                emitMessage(FATAL, std::format("SimpleSubstitutionCipher::parseKey(): Invalid character {}",
                                               CHARACTER_MAP[i]));
                exit(EXIT_CODES::KEY_INVALID);
            }
        }

        this->key.substitution_key = std::move(substring);
    }

private:
    uint64_t getCharacterPositon(char character) {
        if (!this->key.substitution_key.has_value()) {
            emitMessage(FATAL, "SimpleSubstitutionCipher::getCharacterPosition(): key must not be empty!");
            exit(EXIT_CODES::KEY_INVALID);
        }

        for (uint64_t i = 0; i < CHARACTER_MAP_LENGTH; i++) {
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
