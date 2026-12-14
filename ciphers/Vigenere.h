//
// Created by dustyn on 12/8/26.
//

#ifndef CODETALK_VIGENERE_H
#define CODETALK_VIGENERE_H
#include "Cipher.h"
#include "CipherExtras.h"

/*
 * Vigenere and OTP will function almost identically except the keys are stored in different format and vigenere will accept wrapping around, one time pad will not
 */
class VigenereCipher : public Cipher {
public:
    VigenereCipher() {
        this->setCipherType(CipherType::VIGENERE);
        this->key = CipherKey(CipherType::VIGENERE);
        this->key.key_material = std::vector<std::uint8_t>();
    }

    std::string encrypt(std::string plaintext) override {
        if (!this->key.key_material.has_value()) {
            emitMessage(FATAL, "VigenereCipher::encrypt(): Invalid key type or key not set!");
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
                emitMessage(FATAL, std::format("VigenereCipher::encrypt(): Invalid character {}", plaintext[i]));
                exit(EXIT_CODES::INVALID_CHARACTERS_FOUND);
            }


            auto shift_val = (position + (CHARACTER_MAP_LENGTH + this->key.key_material.value()[
                                              i % this->key.key_material.value().size()])) % CHARACTER_MAP_LENGTH;
            ciphertext[i] = CHARACTER_MAP[shift_val];
        }

        return std::move(ciphertext);
    }

    std::string decrypt(std::string &ciphertext) override {
        if (!this->key.key_material.has_value()) {
            emitMessage(FATAL, "VigenereCipher::decrypt(): Invalid key type or key not set!");
            exit(EXIT_CODES::KEY_INVALID);
        }
        std::uint32_t shift = this->key.key_material.value()[0];
        auto result = std::string(ciphertext.length(), '_');


        for (std::uint32_t i = 0; i < ciphertext.length(); i++) {
            auto position = (getCharacterPosition(&ciphertext[i]));

            if (position < 0) {
                emitMessage(FATAL, std::format("VigenereCipher::encrypt(): Invalid character {}", ciphertext[i]));
                exit(EXIT_CODES::INVALID_CHARACTERS_FOUND);
            }

            auto shift_val = (position + (CHARACTER_MAP_LENGTH - this->key.key_material.value()[
                                              i % this->key.key_material.value().size()])) % CHARACTER_MAP_LENGTH;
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
        /*
         * It should be in this format "YOURSTRINGKEYORPASSWORDASLONGASYOUWANTITTOBE"
         */
        std::string shift_key = key.substr(key.find_first_not_of('"'), key.find_last_not_of('"'));
        std::vector<uint8_t> key_numeric_values;

        for (auto &c: shift_key) {
            if (!CHARACTER_MAP.contains(c)) {
                emitMessage(FATAL, std::format("VigenereCipher::parseKey(): Invalid character {}", c));
                exit(EXIT_CODES::INVALID_CHARACTERS_FOUND);
            }

            key_numeric_values.push_back(Cipher::getCharacterPosition(&c));
        }

        this->key.key_material = std::move(key_numeric_values);
    }
};

#endif //CODETALK_VIGENERE_H
