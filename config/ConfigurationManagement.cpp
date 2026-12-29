//
// Created by dustyn on 12/18/26.
//

#include "ConfigurationManagement.h"

#include <cstring>
#include <filesystem>


#include <fstream>
#include <string>
#include <stdexcept>

#include "../parsing/CipherFileParser.h"

#ifdef _WIN32
#include <windows.h>
#else
#include <unistd.h>
#include <pwd.h>
#endif

#include <string>


std::filesystem::path ConfigurationManagement::getConfigDirectory() {
#ifdef _WIN32
    // Windows: use USERPROFILE or HOMEDRIVE+HOMEPATH
    const char *userProfile = std::getenv("USERPROFILE");
    if (userProfile) std::filesystem::path(userProfile) / homePath / CODETALK_DIRECTORY;

    const char *homeDrive = std::getenv("HOMEDRIVE");
    const char *homePath = std::getenv("HOMEPATH");
    if (homeDrive && homePath) {
        return std::filesystem::path(homeDrive) / homePath / CODETALK_DIRECTORY;
    }


    throw std::runtime_error("Cannot determine home directory on Windows");
#else
    // Unix/macOS: prefer HOME env var, fall back to passwd entry
    const char *home = std::getenv("HOME");
    if (home) return std::filesystem::path(home) / CODETALK_DIRECTORY;

    // Fallback: look up the real home from the password database
    struct passwd *pw = getpwuid(getuid());
    if (!pw) {
        throw std::runtime_error("Could not get home directory");
    }

    auto path = std::filesystem::path(pw->pw_dir) / CODETALK_DIRECTORY;
    return path;
#endif
}


void ConfigurationManagement::generateConfigFile() {
    if (!exists(this->configDirectory)) {
        auto result = std::filesystem::create_directory(this->configDirectory);
        if (!result) {
            emitMessage(ERROR, std::format("Could not create directory {}", this->configDirectory));
            exit(EXIT_CODES::INVALID_PARAMETER);
        }
    }

    if (!exists(this->configFilePath)) {
        std::ofstream configFile(this->configFilePath);

        if (!configFile.is_open()) {
            emitMessage(ERROR, std::format("Could not open config file {}!", this->configFilePath));
            exit(EXIT_CODES::INVALID_PARAMETER);
        }

        configFile << "#CodeTalk Configuration File" << std::endl;
        configFile << "#" << DEFAULT_CIPHER_FILE << "=insert_default_cipher_filename_in_default_cipher_directory_here"
                << std::endl;
        configFile << DEFAULT_CIPHER_DIRECTORY << "=" << ConfigurationManagement::getConfigDirectory() << std::endl;
    }
}


CodeTalkConfiguration ConfigurationManagement::parseCodeTalkConfigurationFile() {
    std::ifstream configFile(this->configFilePath);

    if (!configFile.is_open()) {
        emitMessage(ERROR, std::format("Could not open config file {}!", this->configFilePath));
        exit(EXIT_CODES::INVALID_PARAMETER);
    }

    std::optional<std::string> default_directory = std::nullopt;
    std::optional<std::filesystem::path> default_cipher = std::nullopt;


    std::string line;

    while (std::getline(configFile, line)) {
        if (line.starts_with('#')) {
            //Skip comments
            continue;
        }

        if (line.starts_with(DEFAULT_CIPHER_DIRECTORY)) {
            auto key_size = strlen(DEFAULT_CIPHER_DIRECTORY) + 1;
            default_directory = line.substr(key_size, line.size() - key_size);
            emitMessage(DEBUG, std::format(
                            "ConfigurationManagement::parseCodeTalkConfigurationFile(): Default Directory {}",
                            default_directory.value()));
            continue;
        }

        if (line.starts_with(DEFAULT_CIPHER_FILE)) {
            auto key_size = strlen(DEFAULT_CIPHER_FILE) + 1;
            default_cipher = line.substr(key_size, line.size() - key_size);
            emitMessage(DEBUG, std::format(
                            "ConfigurationManagement::parseCodeTalkConfigurationFile(): Default Cipher File {}",
                            default_cipher.value()));
            continue;
        }
    }

    if (default_cipher.has_value() && !default_cipher.value().empty()) {
        Parser parser {default_cipher.value()};

        emitMessage(INFO,std::format("Parsing default cipher file {}", default_cipher.value()));
        parser.parse();
        //We only parse it here to make sure it is valid, if it is not, it will error out and alert the user
        //When it is actually pulled / used it will need to be parsed again

    }


    return CodeTalkConfiguration{default_cipher,(default_directory.value()), configFilePath};
}
