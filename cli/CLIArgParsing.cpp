//
// Created by dustyn on 12/8/26.
//

#include "CLIArgParsing.h"

static void checkDoubleOperation(const Operation operation) {
    if (operation != Operation::NONE) {
        emitMessage(
            ERROR,
            "Multiple operations have been passed to CodeTalk, this is incorrect usage of the program. Use the help flag if you need assistance.");
        //We could continue but when the usage of the program does not make sense it is better to exit so the user can figure out what they are doing wrong
        exit(EXIT_CODES::INVALID_PARAMETER);
    }
}

//Since we will be jumping the index we want to make sure that we are not jumping past a memory boundary
static void checkIfLastArgument(const uint64_t argument, const uint64_t argumentLength, std::string &argumentString) {
    if (argument == argumentLength - 1) {
        emitMessage(ERROR, std::format("You must provide a value for the {} flag!", argumentString));
        exit(EXIT_CODES::MISSING_PARAMETER);
    }
}

//Since we will be jumping the index we want to make sure that we are not jumping past a memory boundary
static bool checkIfLastArgumentNoExit(const uint64_t argument, const uint64_t argumentLength,
                                      std::string &argumentString) {
    if (argument == argumentLength - 1) {
        return true;
    }
    return false;
}

static KeyGenerator::KeyType parseKeyGenerationType(std::string &argument) {
    if (argument == KEY_TYPE_SIMPLE_SUB) {
        return KeyGenerator::KeyType::SIMPLE_SUBSTITUTION_KEY;
    }
    if (argument == KEY_TYPE_ONE_TIME_PAD) {
        return KeyGenerator::KeyType::ONE_TIME_PAD_KEY;
    }
    if (argument == KEY_TYPE_VIGENERE) {
        return KeyGenerator::KeyType::VIGENERE_KEY;
    }

    emitMessage(ERROR, std::format(
                    "You must provided a valid key type for key generation, {} is not valid. Try --help for informatuon.",
                    argument));
    exit(EXIT_CODES::INVALID_PARAMETER);
}

CodeTalkOperation CLIArgParser::parse() {
    Operation operation = Operation::NONE;

    for (uint64_t i = 0; i < arguments.size(); i++) {
        std::string argument = arguments[i];

        /* ******************************************
         * Operations
         * *****************************************/
        if (IS_DECRYPT_OPERATION(argument)) {
            checkDoubleOperation(operation);
            operation = Operation::DECRYPT;
            continue;
        }

        if (IS_ENCRYPT_OPERATION(argument)) {
            checkDoubleOperation(operation);
            operation = Operation::ENCRYPT;
            continue;
        }

        if (IS_GENERATE_KEY(argument)) {
            checkDoubleOperation(operation);
            checkIfLastArgument(i, arguments.size(), argument);
            operation = Operation::GENERATE_KEY;
            this->keyGenerator = KeyGenerator(parseKeyGenerationType(arguments[i + 1]));
            i++;
            continue;
        }

        /* **************************************************
         * Additional needed information on top of options
         ***************************************************/
        if (IS_CIPHER_FILE_PATH(argument)) {
            checkIfLastArgument(i, arguments.size(), argument);
            this->cipherFilePath = std::move(arguments[i + 1]);

            Parser parser{this->cipherFilePath};
            parser.parse();
            this->cipherFileParser = std::move(parser);
            i++;
            continue;
        }

        if (IS_MESSAGE(argument)) {
            checkIfLastArgument(i, arguments.size(), argument);
            this->text = std::move(arguments[i + 1]);
            i++;
            continue;
        }

        /***************************************************
         * Help or advice
         **************************************************/

        if (IS_HELP_OPTION(argument)) {
            printHelp();
        }

        if (IS_ADVICE(argument)) {
            if (!checkIfLastArgumentNoExit(i, arguments.size(), argument) && arguments[i + 1] == ADVICE_ARG_ALL) {
                giveAdvice(true);
            }
            giveAdvice(false);
        }


        /***************************************************
         * Other
         **************************************************/

        if (IS_DUMP_CHARACTER_MAP(argument)) {
            std::cout << "The character map is :  \"" << CHARACTER_MAP_STRING << "\"" << std::endl;
            exit(EXIT_CODES::OK);
        }
    }

    //Get the secret message without needing to add it to shell history
    if (operation == Operation::ENCRYPT && (!this->text.has_value() || this->text.value().empty())) {
        getSecretMessage(this->text.value());
    }

    if (operation == Operation::NONE) {
        emitMessage(ERROR, "An operation is required.");
        exit(EXIT_CODES::MISSING_PARAMETER);
    }


    if (this->keyGenerator.has_value()) {
        //right now theres no length passed as an arg, that may change later but it also doesn't hurt to just give a long key even if you dont use all of it
        std::cout << "Generated key: \"" << this->keyGenerator->generateKey(100) << "\"" << std::endl;
        exit(EXIT_CODES::OK);
    }

    if (!this->cipherFileParser.has_value()) {
        emitMessage(ERROR, "No cipher file specified.");
        exit(EXIT_CODES::MISSING_PARAMETER);
    }

    std::vector<std::unique_ptr<Cipher> > ciphers;
    this->cipherFileParser->extractCiphers(ciphers);

    if (ciphers.empty()) {
        emitMessage(ERROR, "No cipher(s) specified.");
        exit(EXIT_CODES::MISSING_PARAMETER);
    }

    if (!this->text.has_value()) {
        emitMessage(ERROR, "No ciphertext/plaintext specified.");
        exit(EXIT_CODES::MISSING_PARAMETER);
    }

    CodeTalkOperation codeTalkOperation{
        operation,
        format,
        std::move(ciphers),
        this->text.value(),
    };

    return codeTalkOperation;
}
