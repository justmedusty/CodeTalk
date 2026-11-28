//
// Created by dustyn on 11/27/26.
//

#include "CipherFileParser.h"
#include <format>
#include <fstream>

#include "../ciphers/Caesar.h"
#include "../ciphers/SimpleSubsitution.h"
#include "../ciphers/OneTimePad.h"


Cipher *Parser::parseCipherType(std::string line) {
    if (line == CAESAR_STRING) {
        return new CaesarCipher();
    }

    if (line == SIMPLE_SUBSTITUTION_STRING) {
        return new SimpleSubstitutionCipher();
    }

    if (line == ONE_TIME_PAD_STRING) {
        return new OneTimePadCipher();
    }

    //add more as they are implemented

    emitMessage(FATAL, std::format("parseCipherType: Unknown CipherType {}", line));
    exit(EXIT_CODES::CIPHER_INVALID);
}

void Parser::parseCipherKey(std::string line, uint64_t cipherNum) {
    this->ciphers[cipherNum].get()->parseKey(line);
}

CipherExtras Parser::parseCipherExtras(std::string line) {
    if (line.starts_with("EVERY_")) {
        //This is a null cipher extra
        if (line == EVERY_OTHER_STRING) {
            return EVERY_OTHER;
        }

        if (line == EVERY_THIRD_STRING) {
            return EVERY_THIRD;
        }

        if (line == EVERY_FOURTH_STRING) {
            return EVERY_FOURTH;
        }

        if (line == EVERY_FIFTH_STRING) {
            return EVERY_FIFTH;
        }

        if (line == EVERY_SIXTH_STRING) {
            return EVERY_SIXTH;
        }

        if (line == EVERY_SEVENTH_STRING) {
            return EVERY_SEVENTH;
        }

        emitMessage(ERROR, std::format("Parser::parseCipherExtras: Unknown Null Cipher CipherExtras {}", line));
        exit(EXIT_CODES::CIPHER_INVALID);
    }

    if (line.ends_with("TRANSPOSITION")) {
        //This is a transposition cipher
        if (line == ZIGZAG_TRANSPOSITION_STRING) {
            return ZIGZAG_TRANSPOSITION;
        }

        if (line == REVERSE_TRANSPOSITION_STRING) {
            return REVERSE_TRANSPOSITION;
        }

        if (line == COLUMNAR_TRANSPOSITION_STRING) {
            return COLUMNAR_TRANSPOSITION;
        }

        emitMessage(ERROR, std::format("Parser::parseCipherExtras: Unknown Transposition CipherExtras {}", line));
        exit(EXIT_CODES::CIPHER_INVALID);
    }

    emitMessage(ERROR, std::format("Parser::parseCipherExtras: Unknown CipherExtras {}", line));
    exit(EXIT_CODES::CIPHER_INVALID);
}

std::vector<uint8_t> Parser::parseColumnarTranspositionKey(std::string& line) {
    //example COLUMNAR_TRANSPOSITION(5:4,1,3,2,5)
    uint64_t index = line.find('(') + 1;
    std::string key = line.substr(index,line.length() - index);

    int64_t num_elements = 0;

    uint64_t key_index = 0;
    bool in_key = false;
    for (uint64_t i = 0; i < key.length(); i++) {

        if (key[i] == '(' || key[i] == ')') {
            continue;
        }

        if (!in_key) {
            std::string elements_value_string = key.substr(i,key.find(':'));
            num_elements = std::strtoll(elements_value_string.c_str(), reinterpret_cast<char **>(reinterpret_cast<uint64_t>(elements_value_string.c_str()) + elements_value_string.length()), 10);

            if (num_elements < 0) {

            }

        }
    }
}

uint64_t Parser::getNumEntries() {
    std::ifstream entryFile(this->cipherFile);
    if (!entryFile.is_open()) {
        emitMessage(FATAL, std::format("getNumEntries: Could not open file {}", this->cipherFile));
        exit(EXIT_CODES::FILE_NOT_FOUND);
    }
    std::string line;
    uint64_t cipherStartCount = 0;
    uint64_t cipherEndCount = 0;
    while (std::getline(entryFile, line)) {
        if (line == "CIPHER_START") {
            cipherStartCount++;
        }

        if (line == "CIPHER_END") {
            cipherEndCount++;
        }
    }

    if (cipherStartCount != cipherEndCount) {
        emitMessage(
            FATAL, "getNumEntries: Not all CIPHER_START/CIPHER_END tags are valid, some are unopened or unclosed");
        exit(EXIT_CODES::CIPHER_INVALID);
    }

    //Cipher tags are only used by multi cipher cipher files, so if there are none the number of ciphers is one
    uint64_t cipherCount = cipherStartCount == 0 ? 1 : cipherStartCount;

    if (cipherCount > 1) {
        this->stacked_ciphers = true;
    }

    return cipherCount;
}


std::unique_ptr<Cipher> Parser::parseEntry(uint64_t cipherNum) {
    std::ifstream entryFile(this->cipherFile);

    if (!entryFile.is_open()) {
        emitMessage(FATAL, std::format("parseEntry: Could not open file {}", this->cipherFile));
        exit(EXIT_CODES::FILE_NOT_FOUND);
    }

    std::string line;
    bool in_cipher = false;
    bool in_cipher_definition = true; //first thing expected so true to begin with
    bool in_key = false;
    bool in_cipher_extras = false;
    uint64_t cipherCount = 0;

    while (std::getline(entryFile, line)) {
        //Handle comments
        if (line.starts_with('#')) {
            continue;
        }


        if (this->stacked_ciphers) {
            if (line.starts_with(MULTI_START_STRING)) {
                in_cipher = true;
                in_cipher_definition = true;
                continue;
            }
        }

        if (in_cipher_definition) {
            this->ciphers[cipherNum] = std::unique_ptr<Cipher>(parseCipherType(line));
            in_cipher = false;
            in_key = true;
            continue;
        }

        if (in_key) {
            this->ciphers[cipherNum].get()->parseKey(line);
            in_key = false;
            in_cipher_extras = true;
            continue;
        }

        if (in_cipher_extras) {
            parseCipherExtras(line);
        }

        if (this->stacked_ciphers) {
            if (line.starts_with(MULTI_END_STRING)) {
                in_cipher = false;
                cipherCount++;
                continue;
            }
        }
    }
}

void Parser::parse() {
    if (!std::filesystem::exists(this->cipherFile)) {
        emitMessage(FATAL, std::format("The file being passed {} does not exist", this->cipherFile));
        exit(EXIT_CODES::FILE_NOT_FOUND);
    }

    uint64_t numCiphers = getNumEntries();

    for (uint64_t i = 0; i < numCiphers; i++) {
    }
}
