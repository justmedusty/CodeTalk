//
// Created by dustyn on 12/12/26.
//

#include "CodeTalkOperation.h"
#include "CommandLineTools.h"

void CodeTalkOperation::performOperation() {
    switch (this->operation) {
        case ENCRYPT:
            for (int64_t i = 0; i < this->ciphers.size(); i++) {
                auto cipher = this->ciphers[i].get();
                this->input = cipher->encrypt(this->input);
            }
            std::cout << this->input << std::endl;
            exit(EXIT_CODES::OK);
        case DECRYPT:
            for (int64_t i = ciphers.size() - 1; i >= 0; i--) {
                auto cipher = this->ciphers[i].get();
                this->input = cipher->decrypt(this->input);
            }
            std::cout << this->input << std::endl;
            exit(EXIT_CODES::OK);
        default:
            exit(EXIT_CODES::OK);
    }
}
