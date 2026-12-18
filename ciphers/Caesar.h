//
// Created by dustyn on 11/27/26.
//

#ifndef CODETALK_CAESAR_H
#define CODETALK_CAESAR_H
#include "Cipher.h"
#include "CipherExtras.h"


class CaesarCipher : public Cipher {
public:
    CaesarCipher() {
        this->setCipherType(CipherType::CAESAR);
        this->key = CipherKey(CipherType::CAESAR);
        this->key.key_material = std::vector<std::uint8_t>();
    }

    std::string encrypt(std::string plaintext) override {
        emitMessage(WARNING, "Caesar Cipher is not secure and you should not use it for anything serious!");
        if (!this->key.key_material.has_value()) {
            emitMessage(FATAL, "CaesarCipher::encrypt(): Invalid key type or key not set!");
            exit(EXIT_CODES::KEY_INVALID);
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

        std::uint32_t shift = this->key.key_material.value()[0];
        auto ciphertext = std::string(plaintext.length(), '_');

        for (std::uint32_t i = 0; i < plaintext.length(); i++) {
            auto position = (getCharacterPosition(&plaintext[i]));

            if (position < 0) {
                emitMessage(FATAL, std::format("CaesarCipher::encrypt(): Invalid character {}", plaintext[i]));
                exit(EXIT_CODES::INVALID_CHARACTERS_FOUND);
            }

            auto shift_val = (position + shift) % CHARACTER_MAP_LENGTH;
            ciphertext[i] = CHARACTER_MAP[shift_val];
        }

        return std::move(ciphertext);
    }

    std::string decrypt(std::string &ciphertext) override {
        emitMessage(WARNING, "Caesar Cipher is not secure and you should not use it for anything serious!");
        if (!this->key.key_material.has_value()) {
            emitMessage(FATAL, "CaesarCipher::decrypt(): Invalid key type or key not set!");
            exit(EXIT_CODES::KEY_INVALID);
        }
        std::uint32_t shift = this->key.key_material.value()[0];
        auto result = std::string(ciphertext.length(), '_');


        for (std::uint32_t i = 0; i < ciphertext.length(); i++) {
            auto position = (getCharacterPosition(&ciphertext[i]));

            if (position < 0) {
                emitMessage(FATAL, std::format("CaesarCipher::encrypt(): Invalid character {}", ciphertext[i]));
                exit(EXIT_CODES::INVALID_CHARACTERS_FOUND);
            }

            auto shift_val = (position + (CHARACTER_MAP_LENGTH - shift)) % CHARACTER_MAP_LENGTH;
            result[i] = CHARACTER_MAP[shift_val];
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
                removeNullCipher(this->getExtras(), result);
                break;
            case REVERSE_ROW_TRANSPOSITION:
            case ZIGZAG_ROW_TRANSPOSITION:
            case CUSTOM_ROW_TRANSPOSITION:
                undoRowTransposition(this->getExtras(), result, this->key.transposition_order);
                break;
            case CUSTOM_COLUMNAR_TRANSPOSITION:
                undoColumnTransposition(this->getExtras(), result, this->key.transposition_order);
                break;
            case RAIL_FENCE_TRANSPOSITION:
                emitMessage(ERROR, "Rail fence transposition: not implemented!");
                break;
        }

        return std::move(result);
    }

    void parseKey(std::string &key) override {
        emitMessage(WARNING, "Caesar Cipher is not secure and you should not use it for anything serious!");
        std::uint64_t shift_key = 0;
        errno = 0;
        char *endptr;
        shift_key = std::strtoll(key.c_str(), &endptr, 10);
        if (shift_key <= 0) {
            emitMessage(FATAL, std::format("Caesar.h parseKey(): Could not parse key {}", key));
            exit(EXIT_CODES::KEY_INVALID);
        }


        if (errno == ERANGE) {
            //strtoll sets ERANGE when the value is out of range
            emitMessage(ERROR, std::format("Parser::parseTranspositionKey: Num Elements {} is out of range",
                                           key));
            exit(EXIT_CODES::KEY_INVALID);
        }

        if (shift_key > CHARACTER_MAP_LENGTH || shift_key == 0) {
            emitMessage(FATAL, std::format("Caesar.h parseKey(): Invalid shift key {}", shift_key));
            exit(EXIT_CODES::KEY_INVALID);
        }

        if (this->key.key_material.has_value()) {
            this->key.key_material.value().push_back(shift_key);
        } else {
            emitMessage(FATAL, "CaesarCipher::parseKey(): Invalid key type or key not set!");
            exit(EXIT_CODES::KEY_INVALID);
        }
    }
};

#endif //CODETALK_CAESAR_H
