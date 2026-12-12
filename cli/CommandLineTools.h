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


void emitMessage(MessageLevel level, const std::string &message);

void printHelp();

enum Operation {
    ENCRYPT,
    DECRYPT,
    GENERATE_KEY
};


//Command options
#define DECRYPT_OPERATION "--decrypt"
#define DECRYPT_OPERATION_SHORT "--d"
#define IS_DECRYPT_OPERATION(x) (x == DECRYPT_OPERATION || x == DECRYPT_OPERATION_SHORT)

#define ENCRYPT_OPERATION "--encrypt"
#define ENCRYPT_OPERATION_SHORT "--e"
#define IS_ENCRYPT_OPERATION(x) (x == ENCRYPT_OPERATION || x == ENCRYPT_OPERATION_SHORT)

#define CIPHER_FILE_PATH "--cipherfile"
#define CIPHER_FILE_PATH_SHORT "--cf"
#define IS_CIPHER_FILE_PATH(x) (x == CIPHER_FILE_PATH || x == CIPHER_FILE_PATH_SHORT)

#define OUTPUT_FORMAT "--format"
#define OUTPUT_FORMAT_SHORT "--fmt"
#define IS_OUTPUT_FORMAT(x) (x == OUTPUT_FORMAT || x == OUTPUT_FORMAT_SHORT)

#define MESSAGE "--message"
#define MESSAGE_SHORT "--m"
#define IS_MESSAGE(x) (x == MESSAGE || x == MESSAGE_SHORT)

#define GENERATE_KEY "--genkey" // precedes key type
#define GENERATE_KEY_SHORT "--gk"
#define IS_GENERATE_KEY(x) (x == GENERATE_KEY || x == GENERATE_KEY_SHORT)

#define KEY_TYPE_SIMPLE_SUB "simplesub"
#define KEY_TYPE_ONE_TIME_PAD "otp"
#define KEY_TYPE_VIGENERE "vigenere"

#define HELP_OPTIONS "--help"
#define HELP_OPTIONS_SHORT "--h"
#define IS_HELP_OPTION(x) (x == HELP_OPTIONS || x == HELP_OPTIONS_SHORT)

#define ADVICE "--advice"
#define IS_ADVICE(x) (x == ADVICE)



#endif //CODETALK_HELP_H
