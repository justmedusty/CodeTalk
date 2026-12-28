cmake_minimum_required(VERSION 4.3)
project(CodeTalk)

set(CMAKE_CXX_STANDARD 26)

find_package(Boost REQUIRED COMPONENTS unit_test_framework)


add_library(CodeTalkCore
        cli/CommandLineTools.cpp
        parsing/CipherFileParser.cpp
        ciphers/CipherExtras.cpp
        cli/CLIArgParsing.cpp
        cli/KeyGenerator.cpp
        cli/CodeTalkOperation.cpp
        config/ConfigurationManagement.cpp
        config/ConfigurationManagement.h
)

add_executable(CodeTalk
        main.cpp
)

add_executable(CodeTalkTestSuite
        test/CipherParsingTest.cpp
        test/CipherTest.cpp
        test/GenerationHelperFunctionsTest.cpp
        test/ConfigurationParsingTest.cpp)

target_link_libraries(CodeTalkTestSuite PRIVATE
        CodeTalkCore
        Boost::unit_test_framework)

target_link_libraries(CodeTalk PRIVATE CodeTalkCore)
