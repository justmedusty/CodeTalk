//
// Created by dustyn on 11/27/26.
//

#include "CommandLineTools.h"

#include <iostream>
#include <ostream>
#include <random>

#include "../CodeTalk.h"

MessageLevel applicationLogLevel = MessageLevel::ERROR;

void printHelp() {
    std::cout <<
            "This tool is for analog radio modes (FM, SSB, CW, etc) and provides a means for secure communications in a mode where digital encryption is not available."
            << std::endl;
    std::cout <<
            "It will read a specification file from your home directory which will contain a cipher, a key, and any other information needed by the cipher in use."
            << std::endl;
    std::cout <<
            "Communication will take place by voice or morse code, so there are helper functions to convert your encrypted message to phonetic alphabet for easier transmission."
            << std::endl;

    std::cout << std::endl << std::endl;


    std::cout << "To see this help menu, utilize the " << HELP_OPTIONS_ARG << " (long) or " << HELP_OPTIONS_SHORT_ARG <<
            " (short)." << std::endl;

    std::cout << "To see OP-SEC advice, utilize the " << ADVICE_ARG <<
            ". The default output is a random piece of advice, try " << ADVICE_ARG << " " << ADVICE_ARG_ALL <<
            " to dump all advice." << std::endl;

    std::cout << std::endl << std::endl;

    std::cout << "To specify a key generation operation, utilize the " << GENERATE_KEY_ARG << " (long) or " <<
            GENERATE_KEY_SHORT_ARG << " (short) flag." << std::endl;
    std::cout << "Valid key generation options are: " << KEY_TYPE_SIMPLE_SUB << " ," << KEY_TYPE_ONE_TIME_PAD << " ," <<
            KEY_TYPE_VIGENERE << "." << std::endl;

        std::cout << "To dump the character map (mostly for creating your own simple sub ciphers or other ciphers so you know what are valid characters and what are not, utilize the " << DUMP_CHARACTER_MAP_ARG << " (long) or " << DUMP_CHARACTER_MAP_SHORT_ARG << " (short) flag." << std::endl;

    std::cout << std::endl << std::endl;

    std::cout << "To specify a decrypt operation, utilize the " << DECRYPT_OPERATION_ARG << " (long) or " <<
            DECRYPT_OPERATION_SHORT_ARG << " (short) flag." << std::endl;

    std::cout << "To specify an encrypt operation, utilize the " << ENCRYPT_OPERATION_ARG << " (long) or " <<
            ENCRYPT_OPERATION_SHORT_ARG << " (short) flag." << std::endl;

    std::cout << "To specify your cipher file, utilize the " << CIPHER_FILE_PATH_ARG << " (long) or " <<
            CIPHER_FILE_PATH_SHORT_ARG << " (short) flag." << std::endl;

    std::cout << "To specify the message to be encrypted or decrypted, utilize the " << MESSAGE_ARG << " (long) or " <<
            MESSAGE_SHORT_ARG << " (short) flag." << std::endl;
    std::cout <<
            "You do not have to specify the message for encryption operations if you wish to keep your shell history clean. In which case do not pass this argument and you will be prompted by the program."
            << std::endl;

    std::cout << std::endl << std::endl;

    std::cout << "To specify the output or input format, utilize the " << OUTPUT_FORMAT_ARG << " (long) or " <<
            OUTPUT_FORMAT_SHORT_ARG << " (short) flag." << std::endl;

    std::cout << "Valid format options are: " << OUTPUT_FORMAT_NUMERIC_ARG << " (long) or " <<
            OUTPUT_FORMAT_NUMERIC_SHORT_ARG << " (short) ,";
    std::cout << OUTPUT_FORMAT_PHONETIC_ARG << " (long) or " << OUTPUT_FORMAT_PHONETIC_SHORT_ARG << " (short)," <<
            OUTPUT_FORMAT_ALPHANUMERIC_ARG << " (long) (DEFAULT) " << OUTPUT_FORMAT_ALPHANUMERIC_SHORT_ARG <<
            " (short)." << std::endl;

    std::cout << std::endl << std::endl;

    std::cout << "To specify an output log level, utilize the " << OUTPUT_LEVEL_ARG << " (long) or " <<
            OUTPUT_LEVEL_SHORT_ARG << " (short) flag." << std::endl;
    std::cout << "Valid operations are: " << OUTPUT_LEVEL_DEBUG << ", " << OUTPUT_LEVEL_WARN << ", " <<
            OUTPUT_LEVEL_ERROR << ", " << OUTPUT_LEVEL_FATAL << "." << std::endl;




    exit(EXIT_CODES::OK);
}

#define ARRAY_LENGTH 26
static std::array<std::string_view, ARRAY_LENGTH> adviceStrings = {
    "It is important to be brief when communicating encrypted messages; longer transmissions make your location easier to track and attract more attention from scanners.",
    "You should conceal your encrypted message within a layer of legitimate conversation if being listened to, such as \"Hey I have a groupon coupon code for you XYZ, let me know when you are ready to copy it is fairly long\" and then provide the encrypted message.",
    "Avoid using the same frequency for every transmission. Establish a 'frequency hopping' schedule or a pre-arranged list of alternative channels to use if the primary is compromised.",
    "Never use real names, callsigns, or identifiable locations over the air. Use pre-shared aliases or numeric identifiers that have no logical connection to the actual person or place.",
    "Avoid transmitting at the exact same time every day. Predictable patterns allow adversaries to set up listening posts or triangulation equipment in anticipation of your signal.",
    "Keep your voice monotone and calm. Emotional leakage (stress, fear, or excitement) can provide an eavesdropper with intelligence regarding the urgency or nature of the situation.",
    "Use a 'Duress Word', a seemingly normal word integrated into a sentence that signals to the receiver that you are speaking under coercion and the information provided should not be trusted.",
    "Minimize the use of power. Only use enough wattage to reach your target. Over-powering your signal increases your 'RF footprint' and makes it easier for distant stations to locate you.",
    "Avoid reciting the encryption key or the method of encryption over the radio. The 'how' of your security should be established in person before the mission begins.",
    "Implement a 'Read-Back' protocol for critical data. Have the receiver repeat the encrypted string back to you to ensure static or interference hasn't corrupted the message.",
    "Be mindful of background noise. Sirens, specific machinery, or distinct ambient sounds can be used by analysts to pinpoint your physical location.",
    "Use 'Shorthand' or 'Brevity Codes' for common phrases. Instead of saying 'I am moving to the secondary location,' use a single code word like 'Apple' to reduce airtime. For best cover, use common phrases or words that do not sound out of place.",
    "Avoid using common radio jargon like 'Over and Out' or '10-4' if you are trying to blend in. Use the natural language of the 'cover' conversation you are mimicking.",
    "If you suspect you are being monitored, do not suddenly go silent. A sudden drop in traffic is a red flag. Continue low-priority 'chatter' while moving to a secure channel.",
    "Ensure your antenna is not in a highly visible or predictable location. A prominent antenna is a physical marker that invites investigation and signal jamming.",
    "Avoid mentioning the weather or local landmarks in your cover conversation, as these can be used to verify your general geographic region.",
    "Use a 'Checksum' word. End your encrypted string with a word that doesn't belong; if the word is missing or wrong, the receiver knows the message was interrupted.",
    "Limit the number of people who have access to the encryption keys. The more people who know the code, the higher the probability of a leak.",
    "Avoid speaking too slowly. While clarity is important, excessive pausing increases the duration of the transmission and the window for triangulation.",
    "Establish a 'Silence Window.' Agree on times where no one transmits, allowing you to listen for activity or interference on your assigned frequencies.",
    "Use a 'Parrot' or relay station if the distance is too great. This allows the primary sender to use lower power, making them harder to detect than one high-power blast.",
    "Never use the word 'encrypted,' 'code,' or 'secret' over the air. To an eavesdropper, these words are a beacon that tells them exactly what to focus on.",
    "Maintain a transmission log. Reviewing your own patterns helps you identify if you have become predictable in your timing or choice of frequencies.",
    "Avoid using the radio immediately after a significant event. Wait for a randomized interval to prevent adversaries from linking the event to the communication.",
    "Have a 'Burn' plan. Know exactly when to abandon a frequency or a codebook entirely and switch to a backup system if you believe the current one is compromised.",
    "If you are aware of other members of your teams locations even only in a general sense, consider using a directional/beam antenna to tailor your antennas main lobe to the task, minimizing your RF footprint in directions where it is not needed."
};

void giveAdvice(const bool all) {
    if (all) {
        for (const auto &str: adviceStrings) {
            std::cout << str << std::endl;
        }
    } else {
        std::random_device rd;
        std::mt19937 mt(rd());
        //we generally do not want 0 values because that leaves you with the same character. SO the range is 1 to length
        std::uniform_int_distribution<size_t> dist(0, ARRAY_LENGTH - 1);
        uint64_t index = dist(mt);
        emitMessage(DEBUG, std::format("The array index is {}", index));
        std::cout << adviceStrings[index] << std::endl;
    }

    exit(EXIT_CODES::OK);
}

static std::string level2string(MessageLevel level) {
    switch (level) {
        case MessageLevel::DEBUG: return "DEBUG";
        case MessageLevel::INFO: return "INFO";
        case MessageLevel::WARNING: return "WARNING";
        case MessageLevel::ERROR: return "ERROR";
        case MessageLevel::FATAL: return "FATAL";
        default: return "UNKNOWN";
    }
}

void emitMessage(MessageLevel level, const std::string &message) {
    if (level < applicationLogLevel) {
        return;
    }

    std::cout << level2string(level) << ": " << message << std::endl;
}

void getSecretMessage(std::string &secret) {
    std::string message;

    std::cout << "Please enter the message you would like to encrypt:" <<
            std::endl;

    std::cin >> message;

    secret = std::move(message);

    std::cout << std::endl;
    std::cout.flush();
}
