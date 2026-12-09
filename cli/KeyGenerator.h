//
// Created by dustyn on 12/9/26.
//

#ifndef CODETALK_KEYGENERATOR_H
#define CODETALK_KEYGENERATOR_H
#include <cstdint>
#include <string>

class KeyGenerator {
public:
    
    enum KeyType {
        ONE_TIME_PAD_KEY,
        VIGENERE_KEY,
        SIMPLE_SUBSTITUTION_KEY,
    };

    std::string generateKey(KeyType type, std::uint64_t length);

private:
    void convertKey(KeyType type);


    std::string key;
};
#endif //CODETALK_KEYGENERATOR_H
