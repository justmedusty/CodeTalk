//
// Created by dustyn on 12/8/26.
//

#ifndef CODETALK_CLIARGPARSING_H
#define CODETALK_CLIARGPARSING_H
#include "../ciphers/Cipher.h"
#include "../ciphers/OutputConversion.h"
#include "../parsing/CipherFileParser.h"
#include "CommandLineTools.h"
#include "KeyGenerator.h"

class CLIArgParser {
    public:
    CLIArgParser(int argc, char* argv[]);

    void parse();

private:
    std::unique_ptr<Parser> cipherFileParser;
    std::filesystem::path cipherFilePath;
    OutputFormat format;
    std::optional<KeyGenerator> keyGenerator;

};
#endif //CODETALK_CLIARGPARSING_H
