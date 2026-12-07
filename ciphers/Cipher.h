//
// Created by dustyn on 11/27/26.
//

#ifndef CODETALK_CIPHER_H
#define CODETALK_CIPHER_H
#include <cstring>
#include <filesystem>
#include <iostream>
#include <string>
#include <vector>


#include "../CodeTalk.h"
#include "../cli/CommandLineTools.h"
#include "CipherKey.h"

//Shared by all ciphers, this could be modified to include other languages if someone wanted
//no spaces or symbols because it must remain easily speakable. spaces and symbols will be removed during encryption
inline std::string CHARACTER_MAP = "0123456789ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz !?_";
inline auto CHARACTER_MAP_LENGTH = CHARACTER_MAP.length();


class Cipher {
public:
    Cipher() {
        this->type = CipherType::UNKNOWN;
        this->key = CipherKey();
        this->extras = CipherExtras::NONE;
    }

    virtual ~Cipher() = default;

    virtual std::string encrypt(std::string plaintext) = 0;

    virtual std::string decrypt(std::string &ciphertext) = 0;

    /*
     * Since keys for different ciphers will look totally different, we need to have a generic parse function for the key
     */
    virtual void parseKey(std::string &key) = 0;

    static int32_t getCharacterPosition(const char *character) {
        if (!CHARACTER_MAP.contains(*character)) {
            return RETURN_CODES::NOT_FOUND;
        }

        //this is not efficient but it does not need to be. can circle back to it later if needed. The speed that this needs to operate on
        // is human level, not machine level speeds

        for (int32_t i = 0; i < CHARACTER_MAP_LENGTH; i++) {
            if (CHARACTER_MAP[i] == *character) {
                return i;
            }
        }


        emitMessage(MessageLevel::FATAL, "getCharacterPosition() reached the end without returning a value");
        exit(RETURN_CODES::NOT_FOUND);
    }

    [[nodiscard]] CipherType getCipherType() const {
        return this->type;
    }

    CipherKey &getKey() {
        return this->key;
    }

    CipherExtras &getExtras() {
        return this->extras;
    }

    void setCipherType(CipherType cipher_type) {
        this->type = cipher_type;
    }

    void setKey(CipherKey cipher_key) {
        this->key = cipher_key;
    }

    void setExtras(CipherExtras cipher_extras) {
        this->extras = cipher_extras;
    }

protected:
    CipherKey key;
    CipherType type;
    CipherExtras extras;
    std::string inBuffer;
    std::string outBuffer;
};
#endif //CODETALK_CIPHER_H
