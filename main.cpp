#include <iostream>

#include "cli/CommandLineTools.h"
#include "CodeTalk.h"
#include "cli/CLIArgParsing.h"

int main(const int argc, char **argv) {
    std::vector<std::string> arguments;

    if (argc == 1) {
        printHelp();
        exit(EXIT_CODES::OK);
    }

    arguments.assign(argv + 1, argv + argc);

    CLIArgParser argumentParser(arguments);

    CodeTalkOperation operation = argumentParser.parse();

    operation.performOperation();
}
