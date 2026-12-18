//
// Created by dustyn on 12/18/26.
//

#ifndef CODETALK_CONFIGURATIONMANAGEMENT_H
#define CODETALK_CONFIGURATIONMANAGEMENT_H

#define CONFIG_DIRECTORY ".codetalk"
#include <filesystem>


#define CONFIGURATION_FILE "CodeTalk.conf"

class ConfigurationManagement {
public:
    void getHomeDirectory();


    std::filesystem::path getConfigurationFilePath() {
        if (this->configDirectory.empty()) {
            getHomeDirectory();
        }

        return this->configDirectory.append(CONFIGURATION_FILE);
    }

private:
    std::filesystem::path configDirectory;

};
#endif //CODETALK_CONFIGURATIONMANAGEMENT_H
