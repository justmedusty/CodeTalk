//
// Created by dustyn on 12/8/26.
//

#ifndef CODETALK_OUTPUTCONVERSION_H
#define CODETALK_OUTPUTCONVERSION_H
#include <algorithm>
#include <string>
#include "Cipher.h"

namespace OutputFormat {

    enum Format {
        DEFAULT, // "aB_!fH6J? Gyl" ...
        PHONETIC, // "ZERO" "BIG GOLF" "SMALL WHISKEY" "UNDERSCORE" ...
        NUMERIC, // Just number values for the index into char map ie "11 46 5 61" ...
        NONE //This is not valid it is just a placeholder for parsing purposes
    };
    inline std::string NUMERIC_VALUES = "0123456789";
    //"0123456789ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz !?_"

    static inline std::vector<std::string> PHONETIC_MAP = {
        // 0-9
        "ZERO", "ONE", "TWO", "THREE", "FOUR", "FIVE", "SIX", "SEVEN", "EIGHT", "NINE",

        // A-Z (Uppercase)
        "BIG ALPHA", "BIG BRAVO", "BIG CHARLIE", "BIG DELTA", "BIG ECHO", "BIG FOXTROT",
        "BIG GOLF", "BIG HOTEL", "BIG INDIA", "BIG JULIETT", "BIG KILO", "BIG LIMA",
        "BIG MIKE", "BIG NOVEMBER", "BIG OSCAR", "BIG PAPA", "BIG QUEBEC", "BIG ROMEO",
        "BIG SIERRA", "BIG TANGO", "BIG UNIFORM", "BIG VICTOR", "BIG WHISKEY", "BIG XRAY",
        "BIG YANKEE", "BIG ZULU",

        // a-z (Lowercase)
        "SMALL ALPHA", "SMALL BRAVO", "SMALL CHARLIE", "SMALL DELTA", "SMALL ECHO", "SMALL FOXTROT",
        "SMALL GOLF", "SMALL HOTEL", "SMALL INDIA", "SMALL JULIETT", "SMALL KILO", "SMALL LIMA",
        "SMALL MIKE", "SMALL NOVEMBER", "SMALL OSCAR", "SMALL PAPA", "SMALL QUEBEC", "SMALL ROMEO",
        "SMALL SIERRA", "SMALL TANGO", "SMALL UNIFORM", "SMALL VICTOR", "SMALL WHISKEY", "SMALL XRAY",
        "SMALL YANKEE", "SMALL ZULU",

        // Special Characters
        "SPACE", "EXCLAMATION", "QUESTION", "UNDERSCORE"
    };


    static inline std::vector<std::string> convertEncryptedStringToNumericValue(const std::string &encryptedString) {
        std::vector<std::string> result;
        for (auto &c: encryptedString) {
            result.push_back(std::to_string(Cipher::getCharacterPosition(&c)));
        }
        return std::move(result);
    }


    static inline std::vector<std::string> convertEncryptedStringToPhoneticValue(const std::string &encryptedString) {
        std::vector<std::string> result;
        for (auto &c: encryptedString) {
            uint64_t index = Cipher::getCharacterPosition(&c);
            result.push_back(PHONETIC_MAP.at(index));
        }
        return std::move(result);
    }



}


#endif //CODETALK_OUTPUTCONVERSION_H
