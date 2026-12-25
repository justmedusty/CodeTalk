//
// Created by dustyn on 11/27/26.
//

#include "CipherFileParser.h"
#include <format>
#include <fstream>
#include <stack>

#include "../ciphers/Caesar.h"
#include "../ciphers/SimpleSubsitution.h"
#include "../ciphers/OneTimePad.h"
#include "../ciphers/Vigenere.h"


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

    if (line == VIGENERE_STRING) {
        return new VigenereCipher();
    }

    //add more as they are implemented

    emitMessage(FATAL, std::format("parseCipherType: Unknown CipherType {}", line));
    exit(EXIT_CODES::CIPHER_INVALID);
}

void Parser::parseCipherKey(std::string line, std::uint64_t cipherNum) {
    this->ciphers[cipherNum].get()->parseKey(line);
}


void validateTranspositionalKey(std::uint64_t num_columns, std::vector<std::uint8_t> &key) {
    //This can be optimized later
    for (std::uint64_t i = 0; i < num_columns; i++) {
        for (std::uint64_t j = 0; j < key.size(); j++) {
            if (i + 1 == key[j]) {
                goto good;
            }

            if (j == key.size() - 1) {
                goto bad;
            }
        }

    good:
        continue;
    bad:
        emitMessage(ERROR, std::format(
                        "CipherFileParser::validateTranspositionalKey(): the value {} is not found in the key, all values up until {} must be present!",
                        i + 1, num_columns + 1));
        exit(EXIT_CODES::KEY_INVALID);
    }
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

    if (line.contains("TRANSPOSITION")) {
        //This is a transposition cipher
        if (line == ZIGZAG_ROW_TRANSPOSITION_STRING) {
            return ZIGZAG_ROW_TRANSPOSITION;
        }

        if (line == REVERSE_ROW_TRANSPOSITION_STRING) {
            return REVERSE_ROW_TRANSPOSITION;
        }

        if (line.starts_with(CUSTOM_COLUMNAR_TRANSPOSITION_STRING)) {
            return CUSTOM_COLUMNAR_TRANSPOSITION;
        }

        if (line.starts_with(CUSTOM_ROW_TRANSPOSITION_STRING)) {
            return CUSTOM_ROW_TRANSPOSITION;
        }

        emitMessage(ERROR, std::format("Parser::parseCipherExtras: Unknown Transposition CipherExtras {}", line));
        exit(EXIT_CODES::CIPHER_INVALID);
    }

    if (line == "NONE") {
        return NO_EXTRAS;
    }
    std::cout << "HERE!" << std::endl;
    emitMessage(ERROR, std::format("Parser::parseCipherExtras: Unknown CipherExtras {}", line));
    exit(EXIT_CODES::CIPHER_INVALID);
}


std::vector<std::uint8_t> Parser::parseTranspositionKey(const std::string &line) {
    //example CUSTOM_ROW_TRANSPOSITION(5:4,1,3,2,5)
    //example CUSTOM_COLUMNAR_TRANSPOSITION(6:1,4,2,5,4)
    std::uint64_t index = line.find('(') + 1;
    std::string key = line.substr(index, line.length() - index);

    int64_t num_elements = 0;
    std::vector<std::uint8_t> transpositional_keys;

    std::uint64_t key_index = 0;
    bool in_key = false;
    for (std::uint64_t i = 0; i < key.length(); i++) {
        if (key[i] == '(' || key[i] == ')') {
            continue;
        }

        if (!in_key) {
            std::string elements_value_string = key.substr(i, key.length() - key.find(':') - i);
            errno = 0;
            char *endptr;
            num_elements = std::strtoll(elements_value_string.c_str(),
                                        &endptr, 10);

            if (num_elements == 0) {
                emitMessage(ERROR, std::format("Parser::parseTranspositionKey: Could not parse {} as key",
                                               key));
                exit(EXIT_CODES::KEY_INVALID);
            }

            if (errno == ERANGE) {
                //strtoll sets ERANGE when the value is out of range
                emitMessage(ERROR, std::format("Parser::parseTranspositionKey: Num Elements {} is out of range",
                                               key));
                exit(EXIT_CODES::KEY_INVALID);
            }

            if (num_elements < MIN_TRANSPOSITIONAL_COLUMNS || num_elements > MAX_TRANSPOSITIONAL_COLUMNS) {
                emitMessage(ERROR, std::format(
                                "Parser::parseTranspositionKey: Num Elements {} is not valid, should be between {} and {}",
                                key,MIN_TRANSPOSITIONAL_COLUMNS,MAX_TRANSPOSITIONAL_COLUMNS));
                exit(EXIT_CODES::KEY_INVALID);
            }


            while (key[i++] != ':') {
                //jump ahead to the key material
            }
            in_key = true;
        }


        if (in_key) {
            std::uint64_t next_key_value = i;
            while (key[i] == ',' || key[i] == ':') {
                i++;
            }

            if (key[i] == ')') {
                return std::move(transpositional_keys);
            }


            while (key[next_key_value] != ',' && key[next_key_value] != ')') {
                next_key_value++;
            }

            if ((next_key_value - i) > 3) {
                emitMessage(ERROR, std::format(
                                "Parse::parseTranspositionKey(): Your key {} contains too many digits, the maximum column width is {}!",
                                key,MAX_TRANSPOSITIONAL_COLUMNS));
                exit(EXIT_CODES::KEY_INVALID);
            }


            std::string current_value = key.substr(i, key.length() - i);

            errno = 0;
            char *endptr;
            std::uint64_t column_value = std::strtoll(current_value.c_str(), &endptr, 10);

            if (column_value == 0) {
                emitMessage(ERROR, std::format("Parser::parseTranspositionKey: Could not parse {} as key",
                                               current_value));
                exit(EXIT_CODES::KEY_INVALID);
            }

            if (errno == ERANGE) {
                //strtoll sets ERANGE when the value is out of range
                emitMessage(ERROR, std::format("Parser::parseTranspositionKey: Num Elements {} is out of range",
                                               key));
                exit(EXIT_CODES::KEY_INVALID);
            }

            if (num_elements < 1 || num_elements < column_value) {
                emitMessage(ERROR, std::format(
                                "Parser::parseTranspositionKey: Column value {} is not valid, should be between 1 and {}",
                                column_value, num_elements));
                exit(EXIT_CODES::KEY_INVALID);
            }


            i = next_key_value;
            transpositional_keys.push_back(column_value);
        }
    }

    return std::move(transpositional_keys);
}

std::uint64_t Parser::getNumEntries() {
    std::ifstream entryFile(this->cipherFile);
    if (!entryFile.is_open()) {
        emitMessage(FATAL, std::format("getNumEntries: Could not open file {}", this->cipherFile));
        exit(EXIT_CODES::FILE_NOT_FOUND);
    }
    std::stack<std::string> stack;
    std::string line;
    std::uint64_t cipherStartCount = 0;
    std::uint64_t cipherEndCount = 0;
    while (std::getline(entryFile, line)) {
        if (line == "CIPHER_START") {
            if (!stack.empty() && stack.top() == "CIPHER_START") {
                emitMessage(
                    ERROR,
                    "getNumEntries: Not all CIPHER_START/CIPHER_END tags are valid, some are opened without closing the previous");
                exit(EXIT_CODES::CIPHER_INVALID);
            }
            stack.push(line);
            cipherStartCount++;
        }

        if (line == "CIPHER_END") {
            stack.pop(); // pop the CIPHER_START off

            if (!stack.empty() && stack.top() == "CIPHER_START") {
                emitMessage(
                    ERROR,
                    "getNumEntries: Not all CIPHER_START/CIPHER_END tags are valid, some are closed without opening the previous");
                exit(EXIT_CODES::CIPHER_INVALID);
            }

            cipherEndCount++;
        }
    }

    if (cipherStartCount != cipherEndCount) {
        emitMessage(
            ERROR, "getNumEntries: Not all CIPHER_START/CIPHER_END tags are valid, some are unopened or unclosed");
        exit(EXIT_CODES::CIPHER_INVALID);
    }

    //Cipher tags are only used by multi cipher cipher files, so if there are none the number of ciphers is one
    std::uint64_t cipherCount = cipherStartCount == 0 ? 1 : cipherStartCount;

    if (cipherCount > 1) {
        this->stacked_ciphers = true;
    }

    return cipherCount;
}


void Parser::parseEntry(std::uint64_t cipherNum) {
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
    std::uint64_t cipherCount = 0;


    while (std::getline(entryFile, line)) {
        //Handle comments and arbitrary spacing
        if (line.starts_with('#') || line.empty()) {
            continue;
        }


        if (this->stacked_ciphers) {
            if (line.starts_with(MULTI_START_STRING)) {
                in_cipher = true;
                in_cipher_definition = true;
                continue;
            }
        }

        if (cipherCount == cipherNum) {
            if (in_cipher_definition) {
                this->ciphers[cipherNum] = std::unique_ptr<Cipher>(parseCipherType(line));
                in_cipher = false;
                in_key = true;
                in_cipher_definition = false;
                continue;
            }

            if (in_key) {
                this->ciphers[cipherNum].get()->parseKey(line);
                in_key = false;
                in_cipher_extras = true;
                continue;
            }

            if (in_cipher_extras) {
                this->ciphers[cipherNum].get()->setExtras(parseCipherExtras(line));

                if (this->ciphers[cipherNum].get()->getExtras() == CipherExtras::CUSTOM_ROW_TRANSPOSITION || this->ciphers[cipherNum].get()->getExtras() == CipherExtras::CUSTOM_COLUMNAR_TRANSPOSITION ) {
                    auto key = this->ciphers[cipherNum].get()->getKey();
                    key.transposition_order = this->parseTranspositionKey(line);
                    this->ciphers[cipherNum].get()->setKey(key);

                    validateTranspositionalKey(
                        this->ciphers[cipherNum].get()->getKey().transposition_order.value().size(),
                        this->ciphers[cipherNum].get()->getKey().transposition_order.value());
                }

                in_cipher_extras = false;
                return;
            }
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

void Parser::extractCiphers(std::vector<std::unique_ptr<Cipher> > &newCipherLocation) {
    newCipherLocation = std::move(this->ciphers);
}

void Parser::parse() {
    if (!std::filesystem::exists(this->cipherFile)) {
        emitMessage(FATAL, std::format("The file being passed {} does not exist", this->cipherFile));
        exit(EXIT_CODES::FILE_NOT_FOUND);
    }

    const std::uint64_t numCiphers = getNumEntries();
    this->ciphers.resize(numCiphers);

    for (std::uint64_t i = 0; i < numCiphers; i++) {
        this->parseEntry(i);
    }
}
