//
// Created by dustyn on 11/27/26.
//

#ifndef CODETALK_CODETALK_H
#define CODETALK_CODETALK_H

//Program centric definitions
#define DEFAULT_ROW_WIDTH 7
#define DEFAULT_COLUMN_WIDTH 4

#ifdef MORSE_CODE_ONLY
#define CHARACTER_MAP_STRING "0123456789ABCDEFGHIJKLMNOPQRSTUVWXYZ"
#else
#define CHARACTER_MAP_STRING "0123456789ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz !?_"
#endif

    enum CipherType {
        UNKNOWN,
        CAESAR,
        CUSTOM_EXPRESSION,
        ONE_TIME_PAD,
        SIMPLE_SUBSTITUTION,
        VIGENERE
    };

    //Throws random junk in and the only meaningful letter is every Xth character, this is not its own cipher but used in conjunction with another cipher
    enum CipherExtras {
        NO_EXTRAS,
        //Null ciphers, be careful with these I would generally only recommend this for very short messages long ones they will be made incredibly long
        EVERY_OTHER,
        EVERY_THIRD,
        EVERY_FOURTH,
        EVERY_FIFTH,
        EVERY_SIXTH,
        EVERY_SEVENTH,
        //Row/block transpositions
        REVERSE_ROW_TRANSPOSITION, // (7,6,5,4,3,2,1)
        ZIGZAG_ROW_TRANSPOSITION, // (2,5,1,6,3,7,4)
        CUSTOM_ROW_TRANSPOSITION,
        //requires key in cipher file, can be of any length the others are stuck at DEFAULT_ROW_WIDTH (7 at the time of writing this)
        //Column transpositions
        CUSTOM_COLUMNAR_TRANSPOSITION, // (4:4,3,1,2)
        RAIL_FENCE_TRANSPOSITION,
    };


    enum EXIT_CODES {
        OK = 0,
        FILE_NOT_FOUND,
        CIPHER_INVALID,
        EXPRESSION_INVALID,
        KEY_INVALID,
        INVALID_CHARACTERS_FOUND,
        INVALID_PARAMETER,
        MISSING_PARAMETER,
        // add more as needed
    };

    enum RETURN_CODES {
        NOT_FOUND = -1
        //add more as needed
    };

#endif //CODETALK_CODETALK_H
