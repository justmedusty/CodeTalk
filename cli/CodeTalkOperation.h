//
// Created by dustyn on 12/12/26.
//

#ifndef CODETALK_CODETALKOPERATION_H
#define CODETALK_CODETALKOPERATION_H
#include "CommandLineTools.h"
#include "../ciphers/OutputConversion.h"

class CodeTalkOperation {

    CodeTalkOperation(const Operation operation, const OutputFormat format, std::unique_ptr<Cipher> cipherList) {
        this->operation = operation;
        this->outputFormat = format;
        this->ciphers = std::move(cipherList);
    }

    void performOperation();

private:
    std::unique_ptr<Cipher> ciphers;
    OutputFormat outputFormat;
    Operation operation;
};
#endif //CODETALK_CODETALKOPERATION_H
