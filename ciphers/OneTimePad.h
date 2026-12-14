//
// Created by dustyn on 11/28/26.
//

#ifndef CODETALK_ONETIMEPAD_H
#define CODETALK_ONETIMEPAD_H
#include <algorithm>
#include <string>

#include "Cipher.h"
#include "../CodeTalk.h"
#include "../cli/CommandLineTools.h"
#include "../ciphers/CipherExtras.h"

#define BREAK_CHAR '-'
inline std::string NUMERIC = "0123456789";

class OneTimePadCipher : public Cipher {
public:
    OneTimePadCipher() {
        this->setCipherType(CipherType::ONE_TIME_PAD);
        this->key = CipherKey(CipherType::ONE_TIME_PAD);
        this->key.key_material = std::vector<std::uint8_t>();
    }

    std::string encrypt(std::string plaintext) override {
        if (this->key.key_material.value().size() < plaintext.length()) {
            emitMessage(
                FATAL,
                "OneTimePadCipher::encrypt() : Key length is too small! Key length must be at least as long as the message!");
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

        std::string encrypted = std::string(plaintext.length(), '_');

        for (size_t i = 0; i < plaintext.length(); i++) {
            encrypted[i] = CHARACTER_MAP[(getCharacterPosition(&plaintext[i]) + this->key.key_material.value()[i]) %
                                         CHARACTER_MAP_LENGTH];
        }


        return std::move(encrypted);
    }

    std::string decrypt(std::string &ciphertext) override {
        if (!this->key.key_material.has_value()) {
            emitMessage(FATAL, "OneTimePadCipher::decrypt() : Key not found!");
            exit(EXIT_CODES::KEY_INVALID);
        }

        if (this->key.key_material.value().size() < ciphertext.length()) {
            emitMessage(
                FATAL,
                "OneTimePadCipher::encrypt() : Key length is too small! Key length must be at least as long as the message!");
            exit(EXIT_CODES::KEY_INVALID);
        }

        std::string plaintext = std::string(ciphertext.length(), '_');

        for (size_t i = 0; i < plaintext.length(); i++) {
            plaintext[i] = CHARACTER_MAP[(getCharacterPosition(&ciphertext[i]) + (
                                              CHARACTER_MAP_LENGTH - this->key.key_material.value()[i])) %
                                         CHARACTER_MAP_LENGTH];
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
        if (!this->key.key_material.has_value()) {
            emitMessage(FATAL, "OneTimePadCipher::key() : Key not found!");
            exit(EXIT_CODES::KEY_INVALID);
        }
        std::string current_value;
        std::uint64_t index = 0;
        std::uint64_t num_values = std::ranges::count(key,BREAK_CHAR) + 1;
        std::uint64_t current_size = 0;
        std::uint64_t local_index = 0;
        for (std::uint64_t i = 0; i < num_values; i++) {
            current_size = 0;
            std::string current_shift_value = std::string(2, '_');
            while (key[index] != BREAK_CHAR) {
                if (index == key.length()) {
                    break;
                }

                if (current_size > 2) {
                    emitMessage(ERROR, std::format(
                                    "OneTimePadCipher::parseKey(): Discovered an invalid shift value in your OTP key value , it is at the index: ",
                                    index));
                    exit(EXIT_CODES::KEY_INVALID);
                }

                if (!NUMERIC.contains(key[index])) {
                    emitMessage(ERROR, std::format(
                                    "OneTimePad::parseKey(): {} is an invalid cipher shift value, must be numeric.",
                                    key[index]));
                    exit(EXIT_CODES::KEY_INVALID);
                }

                current_shift_value[local_index++] = key[index];
                current_size++;
                index++;
            }

            if (current_size == 1) {
                //For single digits swap em out so we don't end up with 50 for 5
                current_shift_value[1] = current_value[0];
            }

            index++;
            local_index = 0;
            char *endptr;
            int64_t shift_value = std::strtoll(current_shift_value.c_str(), &endptr, 10);

            if (shift_value <= 0 || shift_value > CHARACTER_MAP_LENGTH) {
                emitMessage(ERROR, std::format("OneTimePadCipher::parseKey(): {} is an invalid shift value!",
                                               shift_value));
                exit(EXIT_CODES::KEY_INVALID);
            }

            this->key.key_material->push_back(static_cast<std::uint8_t>(shift_value));
        }
    }

private:
    static void validateKeyValue(std::uint64_t value) {
        if (value > CHARACTER_MAP_LENGTH) {
            emitMessage(ERROR, std::format(
                            "OneTimePadCipher::validateKeyValue(): The value {} is not valid as it is outside the range of the character map length {}",
                            value, CHARACTER_MAP_LENGTH));
        }
    }
};

#endif //CODETALK_ONETIMEPAD_H
