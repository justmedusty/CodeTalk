//
// Created by dustyn on 11/27/26.
//

#ifndef CODETALK_CIPHEREXTRAS_H
#define CODETALK_CIPHEREXTRAS_H
#include "Cipher.h"
void trimTrailingUnderscores(std::string &text);
void applyNullCipher(CipherExtras cipherType, std::string &text);

void removeNullCipher(CipherExtras cipherType, std::string &text);

void applyRowTransposition(CipherExtras cipherType, std::string &text,
                        std::optional<std::vector<std::uint8_t> &> transposition_key);

void undoRowTransposition(CipherExtras cipherType, std::string &text,
                       std::optional<std::vector<std::uint8_t> &> transposition_key);

void applyColumnTransposition(CipherExtras cipherType, std::string &text,
                        std::optional<std::vector<std::uint8_t> &> transposition_key);

void undoColumnTransposition(CipherExtras cipherType, std::string &text,
                       std::optional<std::vector<std::uint8_t> &> transposition_key);
#endif //CODETALK_CIPHEREXTRAS_H
