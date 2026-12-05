//
// Created by dustyn on 11/27/26.
//

#include "CipherExtras.h"

#include <string>
#include "../CodeTalk.h"

void trimTrailingSpaces(std::string &text) {
    while (!text.empty() && text.back() == ' ') {
        text.pop_back();
    }
}

uint64_t countTrailingSpaces(std::string &text) {
    uint64_t counter = text.length();
    uint64_t trailing_spaces = 0;

    for (int64_t i = text.length() - 1; i >= 0; i--) {
        if (text[i] != ' ') {
            return trailing_spaces;
        }
        trailing_spaces++;
    }
}

void applyNullCipher(CipherExtras cipherType, std::string &text) {
    uint64_t nullFactor = 0;

    switch (cipherType) {
        case CipherExtras::EVERY_OTHER: nullFactor = 2;
            break;
        case CipherExtras::EVERY_THIRD: nullFactor = 3;
            break;
        case CipherExtras::EVERY_FOURTH: nullFactor = 4;
            break;
        case CipherExtras::EVERY_FIFTH: nullFactor = 5;
            break;
        case CipherExtras::EVERY_SIXTH: nullFactor = 6;
            break;
        case CipherExtras::EVERY_SEVENTH: nullFactor = 7;
            break;
        default: {
            emitMessage(FATAL, "applyNullCipher: called with non null cipher option");
            exit(EXIT_CODES::CIPHER_INVALID);
        }
    }

    uint64_t extra = text.length() % nullFactor != 0 ? nullFactor - (text.length() % nullFactor) : 0;

    auto padded = std::string((text.length() * nullFactor) + extra, ' ');

    for (int i = 0; i < padded.size(); i++) {
        if (i % nullFactor == 0) {
            continue;
        }

        padded[i] = CHARACTER_MAP[std::rand() % CHARACTER_MAP_LENGTH];
    }

    for (int i = 0; i < text.length(); i++) {
        padded[i * nullFactor] = text[i];
    }

    emitMessage(DEBUG, std::format("applyNullCipher(): Left with {} of size {} original was {} of size {}", padded,
                                   padded.length(), text, text.length()));

    text = std::move(padded);
}

void removeNullCipher(CipherExtras cipherType, std::string &text) {
    uint64_t nullFactor = 0;

    switch (cipherType) {
        case CipherExtras::EVERY_OTHER: nullFactor = 2;
            break;
        case CipherExtras::EVERY_THIRD: nullFactor = 3;
            break;
        case CipherExtras::EVERY_FOURTH: nullFactor = 4;
            break;
        case CipherExtras::EVERY_FIFTH: nullFactor = 5;
            break;
        case CipherExtras::EVERY_SIXTH: nullFactor = 6;
            break;
        case CipherExtras::EVERY_SEVENTH: nullFactor = 7;
            break;
        default: {
            emitMessage(FATAL, "removeNullCipher: called with non null cipher option");
            exit(EXIT_CODES::CIPHER_INVALID);
        }
    }

    auto decoded_text = std::string(text.length() / nullFactor, ' ');


    uint64_t counter = 0;

    for (uint64_t i = 0; i < text.length(); i += nullFactor) {
        decoded_text[counter++] = text[i];
    }
    emitMessage(DEBUG, std::format("removeNullCipher(): Left with {} of size {} original was {} of size {}",
                                   decoded_text, decoded_text.length(), text, text.length()));


    text = std::move(decoded_text);
}

void applyRowTransposition(CipherExtras cipherType, std::string &text,
                           std::optional<std::vector<uint8_t> &> transposition_key) {
    bool need_key = cipherType == CipherExtras::CUSTOM_ROW_TRANSPOSITION;

    if (need_key && !transposition_key.has_value()) {
        emitMessage(FATAL, "applyRowTransposition: called with custom row transposition option with no provided key!");
        exit(EXIT_CODES::CIPHER_INVALID);
    }

    uint64_t row_width = cipherType == CipherExtras::CUSTOM_ROW_TRANSPOSITION
                                ? transposition_key.value().size()
                                : DEFAULT_ROW_WIDTH;

    uint64_t padding_needed = text.length() % row_width != 0 ? row_width - (text.length() % row_width) : 0;

    text.resize(text.length() + padding_needed, ' ');
    auto transposed_text = std::string(text.length(), ' ');

    emitMessage(DEBUG, std::format(
                    "applyRowTransposition: text {} at entry, and untransposed text {} , text length {} transposed text length {}",
                    text,
                    transposed_text, text.length(), transposed_text.length()));

    std::cout << "applytrans: ";
    std::cout << text << std::endl;
    std::cout << transposed_text << std::endl;

    for (uint64_t i = 0; i < text.length(); i += row_width) {
        if (cipherType == CipherExtras::CUSTOM_ROW_TRANSPOSITION) {
            for (uint64_t j = 0; j < row_width; j++) {
                transposed_text[i + j] = text[i + transposition_key.value()[j] - 1];
            }
        } else if (cipherType == CipherExtras::REVERSE_ROW_TRANSPOSITION) {
            for (uint64_t j = 0; j < row_width; j++) {
                transposed_text[i + j] = text[i + (DEFAULT_ROW_WIDTH - 1 - j)];
            }
        } else if (cipherType == CipherExtras::ZIGZAG_ROW_TRANSPOSITION) {
#if DEFAULT_ROW_WIDTH != 7
#error This needs to be changed when the default row width changes
#endif
            transposed_text[i] = text[i + 1];
            transposed_text[i + 1] = text[i + 4];
            transposed_text[i + 2] = text[i + 0];
            transposed_text[i + 3] = text[i + 5];
            transposed_text[i + 4] = text[i + 2];
            transposed_text[i + 5] = text[i + 6];
            transposed_text[i + 6] = text[i + 3];
        } else {
            emitMessage(FATAL, "applyRowTransposition: This branch was never supposed to be taken!");
            exit(EXIT_CODES::CIPHER_INVALID);
        }
    }
    emitMessage(DEBUG, std::format(
                    "applyRowTransposition: text {} at exit, and untransposed text {} , text length {} transposed text length {}",
                    text,
                    transposed_text, text.length(), transposed_text.length()));

    text = std::move(transposed_text);
}

void undoRowTransposition(CipherExtras cipherType, std::string &text,
                          std::optional<std::vector<uint8_t> &> transposition_key) {
    bool need_key = cipherType == CipherExtras::CUSTOM_ROW_TRANSPOSITION;

    if (need_key && !transposition_key.has_value()) {
        emitMessage(FATAL, "undoRowTransposition: called with custom row transposition option with no provided key!");
        exit(EXIT_CODES::CIPHER_INVALID);
    }

    uint64_t row_width = cipherType == CipherExtras::CUSTOM_ROW_TRANSPOSITION
                                ? transposition_key.value().size()
                                : DEFAULT_ROW_WIDTH;

    uint64_t old_size = text.length() - text.length() % row_width;
    text.resize(old_size, ' ');
    auto untransposed_text = std::string(old_size, ' ');

    if (untransposed_text.length() % row_width != 0) {
        emitMessage(FATAL, "WEE WOO WEE WOO");
        std::cout << "TEXT LENGTH " << untransposed_text.length() << " AND ROW WIDTH " << row_width <<
                " REMAINDER IS " << untransposed_text.length() % row_width << std::endl;
    }
    for (uint64_t i = 0; i < text.length(); i += row_width) {
        if (cipherType == CipherExtras::CUSTOM_ROW_TRANSPOSITION) {
            for (uint64_t j = 0; j < row_width; j++) {
                untransposed_text[i + transposition_key.value()[j] - 1] = text[i + j];
            }
        } else if (cipherType == CipherExtras::REVERSE_ROW_TRANSPOSITION) {
            for (uint64_t j = 0; j < row_width; j++) {
                untransposed_text[i + (DEFAULT_ROW_WIDTH - j - 1)] = text[i + j];
            }
        } else if (cipherType == CipherExtras::ZIGZAG_ROW_TRANSPOSITION) {
#if DEFAULT_ROW_WIDTH != 7
#error This needs to be changed when the default row width changes
#endif

            untransposed_text[i + 3] = text[i + 6];
            untransposed_text[i + 6] = text[i + 5];
            untransposed_text[i + 2] = text[i + 4];
            untransposed_text[i + 5] = text[i + 3];
            untransposed_text[i + 0] = text[i + 2];
            untransposed_text[i + 4] = text[i + 1];
            untransposed_text[i + 1] = text[i];
        } else {
            emitMessage(FATAL, "applyRowTransposition: This branch was never supposed to be taken!");
            exit(EXIT_CODES::CIPHER_INVALID);
        }
    }
    emitMessage(DEBUG, std::format(
                    "undoRowTransposition: text {} at exit, and untransposed text {} , text length {} transposed text length {}",
                    text,
                    untransposed_text, text.length(), untransposed_text.length()));

    if (countTrailingSpaces(untransposed_text) > 1) {
        trimTrailingSpaces(untransposed_text);
    }
    text = std::move(untransposed_text);
}

void applyColumnTransposition(CipherExtras cipherType, std::string &text,
                              std::optional<std::vector<uint8_t> &> transposition_key) {
    bool need_key = cipherType == CipherExtras::CUSTOM_COLUMNAR_TRANSPOSITION;

    if (need_key && !transposition_key.has_value()) {
        emitMessage(FATAL, "undoTransposition: called with columnar transposition option with no provided key!");
        exit(EXIT_CODES::CIPHER_INVALID);
    }

    uint64_t column_width = cipherType == CipherExtras::CUSTOM_COLUMNAR_TRANSPOSITION
                            ? transposition_key.value().size()
                            : DEFAULT_COLUMN_WIDTH;

    uint64_t column_grid_width = column_width * column_width;

    uint64_t padding_needed = text.length() % column_grid_width != 0 ? column_grid_width - (text.length() % column_grid_width) : 0;

    text.resize(text.length() + padding_needed, ' ');

    std::string transposed_text = std::string(text.length() + padding_needed, ' ');

    emitMessage(DEBUG, std::format(
                    "applyColumnTransposition: text {} at entry, and untransposed text {} , text length {} transposed text length {}",
                    text,
                    transposed_text, text.length(), transposed_text.length()));

    auto from_grid = reinterpret_cast<char **>(text.data());
    auto to_grid = reinterpret_cast<char **>(transposed_text.data());

    for (uint64_t i = 0; i < text.length(); i += column_grid_width) {
        if (cipherType == CipherExtras::CUSTOM_ROW_TRANSPOSITION) {
            for (uint64_t j = 0; j < column_width; j++) {
                transposed_text[i + j] = text[i + transposition_key.value()[j] - 1];
            }
        } else if (cipherType == CipherExtras::REVERSE_ROW_TRANSPOSITION) {
            for (uint64_t j = 0; j < column_width; j++) {
                transposed_text[i + j] = text[i + (DEFAULT_ROW_WIDTH - 1 - j)];
            }
        } else if (cipherType == CipherExtras::ZIGZAG_ROW_TRANSPOSITION) {
#if DEFAULT_ROW_WIDTH != 7
#error This needs to be changed when the default row width changes
#endif
            transposed_text[i] = text[i + 1];
            transposed_text[i + 1] = text[i + 4];
            transposed_text[i + 2] = text[i + 0];
            transposed_text[i + 3] = text[i + 5];
            transposed_text[i + 4] = text[i + 2];
            transposed_text[i + 5] = text[i + 6];
            transposed_text[i + 6] = text[i + 3];
        } else {
            emitMessage(FATAL, "applyRowTransposition: This branch was never supposed to be taken!");
            exit(EXIT_CODES::CIPHER_INVALID);
        }
    }



    emitMessage(DEBUG, std::format(
                    "applyColumnTransposition: text {} at exit, and untransposed text {} , text length {} transposed text length {}",
                    text,
                    transposed_text, text.length(), transposed_text.length()));

    text = std::move(transposed_text);

}

void undoColumnTransposition(CipherExtras cipherType, std::string &text,
                             std::optional<std::vector<uint8_t> &> transposition_key) {
    bool need_key = cipherType == CipherExtras::CUSTOM_COLUMNAR_TRANSPOSITION;

    if (need_key && !transposition_key.has_value()) {
        emitMessage(FATAL, R"(undoTransposition: called with columnar transposition option with no provided key!)");
        exit(EXIT_CODES::CIPHER_INVALID);
    }

    uint64_t column_width = cipherType == CipherExtras::CUSTOM_COLUMNAR_TRANSPOSITION
                            ? transposition_key.value().size()
                            : DEFAULT_COLUMN_WIDTH;

    uint64_t column_grid_width = column_width * column_width;

    const uint64_t old_size = text.length() - text.length() % column_width;

    text.resize(old_size, ' ');
    auto untransposed_text = std::string(old_size, ' ');

    if (untransposed_text.length() % column_grid_width != 0) {
        emitMessage(FATAL, "WEE WOO WEE WOO");
        std::cout << "TEXT LENGTH " << untransposed_text.length() << " AND COLUMN GRID WIDTH " << column_grid_width <<
                " REMAINDER IS " << untransposed_text.length() % column_grid_width << std::endl;
    }

    for (uint64_t i = 0; i < text.length(); i += column_grid_width) {
        if (cipherType == CipherExtras::CUSTOM_ROW_TRANSPOSITION) {

        } else if (cipherType == CipherExtras::REVERSE_ROW_TRANSPOSITION) {
            for (uint64_t j = 0; j < column_width; j++) {
            }
        } else if (cipherType == CipherExtras::ZIGZAG_ROW_TRANSPOSITION) {
#if DEFAULT_COLUMN_WIDTH != 4
#error This needs to be changed when the default row width changes
#endif

            untransposed_text[i + 3] = text[i + 6];
            untransposed_text[i + 6] = text[i + 5];
            untransposed_text[i + 2] = text[i + 4];
            untransposed_text[i + 5] = text[i + 3];
            untransposed_text[i + 0] = text[i + 2];
            untransposed_text[i + 4] = text[i + 1];
            untransposed_text[i + 1] = text[i];
        } else {
            emitMessage(FATAL, "applyRowTransposition: This branch was never supposed to be taken!");
            exit(EXIT_CODES::CIPHER_INVALID);
        }
    }

    if (countTrailingSpaces(untransposed_text) > 1) {
        trimTrailingSpaces(untransposed_text);
    }
    text = std::move(untransposed_text);
}
