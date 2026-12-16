//
// Created by dustyn on 11/27/26.
//

#ifndef CODETALK_HELP_H
#define CODETALK_HELP_H
#include <string>

enum MessageLevel {
    DEBUG,
    INFO,
    WARNING,
    ERROR,
    FATAL
};

extern MessageLevel applicationLogLevel;

void emitMessage(MessageLevel level, const std::string &message);

void getSecretMessage(std::string &secret);

void printHelp();

void giveAdvice(bool all);

enum Operation {
    ENCRYPT,
    DECRYPT,
    GENERATE_KEY,
    NONE
};


//Command options
#define DECRYPT_OPERATION_ARG "--decrypt"
#define DECRYPT_OPERATION_SHORT_ARG "--d"
#define IS_DECRYPT_OPERATION(x) (x == DECRYPT_OPERATION_ARG || x == DECRYPT_OPERATION_SHORT_ARG)

#define ENCRYPT_OPERATION_ARG "--encrypt"
#define ENCRYPT_OPERATION_SHORT_ARG "--e"
#define IS_ENCRYPT_OPERATION(x) (x == ENCRYPT_OPERATION_ARG || x == ENCRYPT_OPERATION_SHORT_ARG)

#define CIPHER_FILE_PATH_ARG "--cipher-file"
#define CIPHER_FILE_PATH_SHORT_ARG "--cf"
#define IS_CIPHER_FILE_PATH(x) (x == CIPHER_FILE_PATH_ARG || x == CIPHER_FILE_PATH_SHORT_ARG)

#define OUTPUT_FORMAT_ARG "--format"
#define OUTPUT_FORMAT_SHORT_ARG "--fmt"
#define IS_OUTPUT_FORMAT(x) (x == OUTPUT_FORMAT_ARG || x == OUTPUT_FORMAT_SHORT_ARG)

#define OUTPUT_FORMAT_ALPHANUMERIC_ARG "alphanumeric"
#define OUTPUT_FORMAT_ALPHANUMERIC_SHORT_ARG "an"
#define IS_OUTPUT_FORMAT_ALPHANUMERIC(x) (x == OUTPUT_FORMAT_ALPHANUMERIC_ARG || x == OUTPUT_FORMAT_ALPHANUMERIC_SHORT_ARG)

#define OUTPUT_FORMAT_NUMERIC_ARG "numeric"
#define OUTPUT_FORMAT_NUMERIC_SHORT_ARG "num"
#define IS_OUTPUT_FORMAT_NUMERIC(x) (x == OUTPUT_FORMAT_NUMERIC_ARG || x == OUTPUT_FORMAT_NUMERIC_SHORT_ARG)

#define OUTPUT_FORMAT_PHONETIC_ARG "phonetic"
#define OUTPUT_FORMAT_PHONETIC_SHORT_ARG "ph"
#define IS_OUTPUT_FORMAT_PHONETIC(x) (x == OUTPUT_FORMAT_PHONETIC_ARG || x == OUTPUT_FORMAT_PHONETIC_SHORT_ARG)

#define MESSAGE_ARG "--message"
#define MESSAGE_SHORT_ARG "--m"
#define IS_MESSAGE(x) (x == MESSAGE_ARG || x == MESSAGE_SHORT_ARG)

#define GENERATE_KEY_ARG "--generate-key" // precedes key type
#define GENERATE_KEY_SHORT_ARG "--gk"
#define IS_GENERATE_KEY(x) (x == GENERATE_KEY_ARG || x == GENERATE_KEY_SHORT_ARG)

#define KEY_TYPE_SIMPLE_SUB "simplesub"
#define KEY_TYPE_ONE_TIME_PAD "otp"
#define KEY_TYPE_VIGENERE "vigenere"

#define HELP_OPTIONS_ARG "--help"
#define HELP_OPTIONS_SHORT_ARG "--h"
#define IS_HELP_OPTION(x) (x == HELP_OPTIONS_ARG || x == HELP_OPTIONS_SHORT_ARG)

#define ADVICE_ARG "--advice"
#define IS_ADVICE(x) (x == ADVICE_ARG)
#define ADVICE_ARG_ALL "all"

#define OUTPUT_LEVEL_ARG "--output-level"
#define OUTPUT_LEVEL_SHORT_ARG "--ol"
#define IS_OUTPUT_LEVEL(x) (x == OUTPUT_LEVEL_ARG || x == OUTPUT_LEVEL_SHORT_ARG)

#define DUMP_CHARACTER_MAP_ARG "--dump-character-map"
#define DUMP_CHARACTER_MAP_SHORT_ARG "--dcm"
#define IS_DUMP_CHARACTER_MAP(x) (x == DUMP_CHARACTER_MAP_ARG || x == DUMP_CHARACTER_MAP_SHORT_ARG)

#define OUTPUT_LEVEL_DEBUG "debug"
#define IS_OUTPUT_LEVEL_DEBUG(x) (x == OUTPUT_LEVEL_DEBUG)
#define OUTPUT_LEVEL_WARN "warn"
#define IS_OUTPUT_LEVEL_WARN(x) (x == OUTPUT_LEVEL_WARN)
#define OUTPUT_LEVEL_ERROR "error"
#define IS_OUTPUT_LEVEL_ERROR(x) (x == OUTPUT_LEVEL_ERROR)
#define OUTPUT_LEVEL_FATAL "fatal"
#define IS_OUTPUT_LEVEL_FATAL(x) (x == OUTPUT_LEVEL_FATAL)


#endif //CODETALK_HELP_H
