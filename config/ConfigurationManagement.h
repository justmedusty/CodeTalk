//
// Created by dustyn on 12/18/26.
//

#ifndef CODETALK_CONFIGURATIONMANAGEMENT_H
#define CODETALK_CONFIGURATIONMANAGEMENT_H

#define CONFIG_DIRECTORY ".codetalk"
#include <filesystem>
#include <iostream>

#include "../CodeTalk.h"
#include "../cli/CommandLineTools.h"

#define CODETALK_DIRECTORY ".codetalk"
#define CONFIGURATION_FILE "CodeTalk.conf"

#define DEFAULT_CIPHER_FILE "DEFAULT_CIPHER"
#define DEFAULT_CIPHER_DIRECTORY "DEFAULT_CIPHER_DIRECTORY"

class CodeTalkConfiguration {
public:
    CodeTalkConfiguration(std::optional<std::filesystem::path> defaultCipherFile,const std::filesystem::path &configDirectory, const std::filesystem::path &configFilePath) {
        this->defaultCipherFile = std::move(defaultCipherFile);
        this->configDirectory = configDirectory;
        this->configFile = configFilePath;
    }

    std::optional<std::filesystem::path> defaultCipherFile;
    std::filesystem::path configDirectory;
    std::filesystem::path configFile;
};


class ConfigurationManagement {
public:

    ConfigurationManagement() {
        this->configDirectory = ConfigurationManagement::getConfigDirectory();
        this->configFilePath = this->getConfigurationFilePath();
        this->generateConfigFile();
    }

    std::filesystem::path getConfigDirectory();


    std::filesystem::path getConfigurationFilePath() {
        if (this->configDirectory.empty()) {
            try {
                this->configDirectory = getConfigDirectory();
            } catch (std::runtime_error &e) {
                std::cerr << e.what() << std::endl;
                emitMessage(
                    ERROR,
                    "getConfigurationFilePath(): Encountered an error while trying to determine the config directory!");
                exit(EXIT_CODES::FILE_NOT_FOUND);
            }
        }

        this->configFilePath = std::filesystem::path {this->configDirectory.string() + '/' + (CONFIGURATION_FILE)};

        return this->configFilePath;
    }

    CodeTalkConfiguration parseCodeTalkConfigurationFile();

private:
    std::filesystem::path configDirectory;
    std::filesystem::path configFilePath;

    void generateConfigFile();
};


#endif //CODETALK_CONFIGURATIONMANAGEMENT_H
