//
// Created by dustyn on 12/12/26.
//

#ifndef CODETALK_CODETALKOPERATION_H
#define CODETALK_CODETALKOPERATION_H
#include "CommandLineTools.h"
#include "../ciphers/OutputConversion.h"

//Just for encrypt and decrypt operations key gen will be handled elsewhere
class CodeTalkOperation {
public:
    CodeTalkOperation(const Operation operation, const OutputFormat::Format format, std::vector<std::unique_ptr<Cipher>> cipherList,
                      std::string &input) {
        this->operation = operation;
        this->outputFormat = format;
        this->ciphers = std::move(cipherList);
        this->input = std::move(input);
    }

    void performOperation();

private:
   std::vector<std::unique_ptr<Cipher>> ciphers;
    std::string input;
    OutputFormat::Format outputFormat;
    Operation operation;
};
#endif //CODETALK_CODETALKOPERATION_H
