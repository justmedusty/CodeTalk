//
// Created by dustyn on 12/8/26.
//

#ifndef CODETALK_CLIARGPARSING_H
#define CODETALK_CLIARGPARSING_H
#include "CodeTalkOperation.h"
#include "../ciphers/Cipher.h"
#include "../ciphers/OutputConversion.h"
#include "../parsing/CipherFileParser.h"
#include "CommandLineTools.h"
#include "KeyGenerator.h"

class CLIArgParser {
    public:
    explicit CLIArgParser(std::vector<std::string> arguments) {
        this->arguments = std::move(arguments);
        this->format = OutputFormat::NONE;
        this->keyGenerator = std::optional<KeyGenerator>(std::nullopt);
    };

     CodeTalkOperation parse();

private:
    std::vector<std::string> arguments;
    std::unique_ptr<Parser> cipherFileParser;
    std::filesystem::path cipherFilePath;
    OutputFormat::Format format;
    std::optional<KeyGenerator> keyGenerator;
    std::optional<std::string> text;

};
#endif //CODETALK_CLIARGPARSING_H
