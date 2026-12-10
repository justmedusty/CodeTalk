cmake_minimum_required(VERSION 4.3)
project(CodeTalk)

set(CMAKE_CXX_STANDARD 26)

find_package(Boost REQUIRED COMPONENTS unit_test_framework)


add_library(CodeTalkCore
        ciphers/Cipher.h
        cli/CommandLineTools.cpp
        cli/CommandLineTools.h
        CodeTalk.h
        ciphers/CipherKey.h
        parsing/CipherFileParser.cpp
        parsing/CipherFileParser.h
        ciphers/Caesar.h
        ciphers/CipherExtras.cpp
        ciphers/CipherExtras.h
        ciphers/SimpleSubsitution.h
        ciphers/OneTimePad.h
        cli/CLIArgParsing.cpp
        cli/CLIArgParsing.h
        ciphers/Vigenere.h
        ciphers/OutputConversion.h
        cli/KeyGenerator.cpp
        cli/KeyGenerator.h
)

add_executable(CodeTalk main.cpp
)

add_executable(CodeTalkTestSuite
        test/CipherParsingTest.cpp
        test/CipherTest.cpp
        test/GenerationHelperFunctionsTest.cpp)

target_link_libraries(CodeTalkTestSuite PRIVATE
        CodeTalkCore
        Boost::unit_test_framework)

target_link_libraries(CodeTalk PRIVATE CodeTalkCore)

add_test(CodeTalkTestSuite, CipherTest)