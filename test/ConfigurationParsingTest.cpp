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
    putenv(std::string{"HOME=/tmp"}.data());
#endif
    auto path = std::filesystem::path{std::string{"/home/"} + "dustyn/" + CONFIG_DIRECTORY};
    std::cout << path << std::endl;
    BOOST_ASSERT(!path.empty());
    BOOST_ASSERT(path == "/tmp/.codetalk");
}



BOOST_AUTO_TEST_CASE(config_file_creation_test) {
#ifdef _WIN32
#error this test is not implemented for Windows
#else
    putenv(std::string{"HOME=/tmp"}.data());
#endif
    auto path = std::filesystem::path{std::string{"/home/"} + "dustyn/" + CONFIG_DIRECTORY};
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
            std::string expected = std::string{DEFAULT_CIPHER_DIRECTORY} + "=" + static_cast<std::string>(path);
            BOOST_ASSERT(line == expected);
        }

        std::cout << counter << std::endl;
        counter++;

    }

    BOOST_ASSERT(counter == 3);
}