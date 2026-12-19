//
// Created by dustyn on 12/18/26.
//

#include "ConfigurationManagement.h"

#include <filesystem>


#include <fstream>
#include <string>
#include <stdexcept>

#ifdef _WIN32
#include <windows.h>
#else
#include <unistd.h>
#include <pwd.h>
#endif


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
        std::filesystem::create_directory(this->configDirectory);
    }

    if (!exists(this->configFilePath)) {
        std::ofstream configFile(this->configFilePath);

        if (!configFile.is_open()) {
            emitMessage(ERROR,std::format("Could not open config file {}!", this->configFilePath));
            exit(EXIT_CODES::INVALID_PARAMETER);
        }

        configFile << "#CodeTalk Configuration File" << std::endl;
        configFile << "#" << DEFAULT_CIPHER_KEY << "=insert_default_cipher_filename_in_default_cipher_directory_here" << std::endl;
        configFile << DEFAULT_CIPHER_DIRECTORY << "=" << this->getConfigDirectory() << std::endl;

    }
}


CodeTalkConfiguration parseCodeTalkConfigurationFile() {

}