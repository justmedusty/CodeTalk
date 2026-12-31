//
// Created by dustyn on 12/28/26.
//

#include <fstream>
#include <boost/test/unit_test.hpp>
#include "../config/ConfigurationManagement.h"


BOOST_AUTO_TEST_CASE(config_parsing_test) {
#ifdef _WIN32
#error this test is not implemented for Windows
#else
    std::filesystem::remove_all("/tmp/.codetalk");
    std::string env{"HOME=/tmp"};
    putenv(env.data());
#endif
    ConfigurationManagement configuration{};
    const auto path = configuration.getConfigDirectory();
    std::cout << path << std::endl;
    BOOST_ASSERT(!path.empty());
    BOOST_ASSERT(path == "/tmp/.codetalk");
}



BOOST_AUTO_TEST_CASE(config_file_creation_test) {
#ifdef _WIN32
#error this test is not implemented for Windows
#else
    std::filesystem::remove_all("/tmp/.codetalk");
    std::string env{"HOME=/tmp"};
    putenv(env.data());
#endif
    auto path = std::filesystem::path{std::string{"/tmp/"} + CONFIG_DIRECTORY};
    std::filesystem::path configFile = path.string() + '/' + std::string{CONFIGURATION_FILE};

    ConfigurationManagement configuration{};

    std::ifstream ifs{configFile};
    std::string line;
    uint64_t counter = 0;
    while (std::getline(ifs, line)) {
        if (counter == 0) {
            BOOST_ASSERT(line == "#CodeTalk Configuration File");
        }

        if (counter == 1) {
            std::string expected = "#" + std::string{DEFAULT_CIPHER_FILE} + "=insert_default_cipher_filename_in_default_cipher_directory_here";
            BOOST_ASSERT(line == expected);
        }


        if (counter == 2) {
            std::string expected =  std::string{DEFAULT_CIPHER_DIRECTORY} + "=" + "\"" + static_cast<std::string>(path) + "\"";
            std::cout << expected << std::endl;
            std::cout << line << std::endl;
            BOOST_ASSERT(line == expected);
        }

        std::cout << counter << std::endl;
        counter++;

    }

    BOOST_ASSERT(counter == 3);
}

BOOST_AUTO_TEST_CASE(config_file_parsing_test) {
#ifdef _WIN32
#error this test is not implemented for Windows
#else
    std::filesystem::remove_all("/tmp/.codetalk");
    std::string env{"HOME=/tmp"};
    putenv(env.data());
#endif
    auto path = std::filesystem::path{std::string{"/tmp/"} + CONFIG_DIRECTORY};
    std::filesystem::path configFile = path.string() + '/' + std::string{CONFIGURATION_FILE};

    ConfigurationManagement configuration{};

    std::ifstream ifs{configFile};
    std::string line;

    auto config = configuration.parseCodeTalkConfigurationFile();
    std::cout << config.configDirectory.string() << std::endl;
    std::cout << config.configFile.string() << std::endl;
    BOOST_ASSERT(config.configDirectory.string() == path.string());
    BOOST_ASSERT(config.configFile.string() == configFile.string());
    BOOST_ASSERT(config.defaultCipherFile == std::nullopt);

}