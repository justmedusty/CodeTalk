//
// Created by dustyn on 11/27/26.
//

#ifndef CODETALK_CIPHERFILEPARSER_H
#define CODETALK_CIPHERFILEPARSER_H
#include <filesystem>
#include "../ciphers/Cipher.h"
#include "../ciphers/CipherKey.h"

#define MIN_TRANSPOSITIONAL_COLUMNS 2
#define MAX_TRANSPOSITIONAL_COLUMNS 50 //arbitrary but should be fine as a limit
//String definitions used for parsing cipher files
#define CAESAR_STRING "CAESAR"
#define SIMPLE_SUBSTITUTION_STRING "SIMPLE_SUBSTITUTION"
#define ONE_TIME_PAD_STRING "ONE_TIME_PAD"
#define VIGENERE_STRING "VIGENERE"

#define MULTI_START_STRING "CIPHER_START"
#define MULTI_END_STRING "CIPHER_END"

#define EVERY_OTHER_STRING "EVERY_OTHER"
#define EVERY_THIRD_STRING "EVERY_THIRD"
#define EVERY_FOURTH_STRING "EVERY_FOURTH"
#define EVERY_FIFTH_STRING "EVERY_FIFTH"
#define EVERY_SIXTH_STRING "EVERY_SIXTH"
#define EVERY_SEVENTH_STRING "EVERY_SEVENTH"

#define ZIGZAG_ROW_TRANSPOSITION_STRING "ZIGZAG_ROW_TRANSPOSITION"
#define REVERSE_ROW_TRANSPOSITION_STRING "REVERSE_ROW_TRANSPOSITION"
#define CUSTOM_ROW_TRANSPOSITION_STRING "CUSTOM_ROW_TRANSPOSITION"
#define CUSTOM_COLUMNAR_TRANSPOSITION_STRING "CUSTOM_COLUMNAR_TRANSPOSITION"




class Parser {
public:

    explicit Parser(std::filesystem::path cipherFile) {
        this->stacked_ciphers = false; //assumes not stacked
        this->cipherFile = std::move(cipherFile);
        this->ciphers = std::vector<std::unique_ptr<Cipher> >();
    };
    bool stacked_ciphers;
    void extractCiphers(std::vector<std::unique_ptr<Cipher>>& ciphers);
    void parse();

private:

    std::uint64_t getNumEntries();
    void parseEntry(std::uint64_t cipherNum);
    static std::vector<std::uint8_t> parseTranspositionKey(const std::string& line);
    static Cipher *parseCipherType(std::string line);
    void parseCipherKey(std::string line,std::uint64_t cipherNum);
    static CipherExtras parseCipherExtras(std::string line);

    // Stacked ciphers are a possibility so it should include a list/ vector
    std::vector<std::unique_ptr<Cipher> > ciphers;
    std::filesystem::path cipherFile;
};
#endif //CODETALK_CIPHERFILEPARSER_H
