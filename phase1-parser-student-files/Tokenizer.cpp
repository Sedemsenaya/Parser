// Created by Ali Kooshesh on 9/26/23.
//
#include <iostream>
#include "Tokenizer.hpp"
#include "constants.hpp"

Tokenizer::Tokenizer(std::string inputFileName) {
    inputStream.open(inputFileName, std::ios::in);
}

Token Tokenizer::getToken() {
    // Return the next token in the input file
    // If you keep calling getToken() until you hit EOF, it should return
    // all the tokens in the file, in order.
    // If you hit something that is not a valid token, you should:
    //    1. print the appropriate error message from constants.hpp,
    //    2. print the offending character you saw, and
    //    3. exit using the appropriate error code from constants.hpp.


    if(!inputStream.is_open()){
        std::cerr << errorMessages[E_BAD_INPUT_FILE] << std::endl;
        exit(E_BAD_INPUT_FILE);
    }
    if (_hasUngottenToken) {
        _hasUngottenToken = false;
        return lastToken;
    }

        char c;
        inputStream >> c;

        if (inputStream.eof()) {
            lastToken.eof() = true;
            lastToken.symbol() = '\0';
            lastToken.quotedString() = "";
            return lastToken;
        }

//        Token token;

        if (isASymbol(c)) {
            lastToken.symbol() = c;
            lastToken.quotedString() = "";
        } else if (c == '"') {
            inputStream.putback(c);
            lastToken.quotedString() = readQuotedString();
            lastToken.symbol() = '"';
        } else if (lastToken.eof()) {
            lastToken.symbol() = c;
            lastToken.quotedString() = "";
            lastToken.eof() = true;
        }

        else {
            std::cerr << errorMessages[E_BAD_TOKEN] << c << std::endl;
            exit(E_BAD_TOKEN);
        }
        return lastToken;

}

bool Tokenizer::isASymbol(char c) {
    // Return true if the character c is one of our single-character tokens
    if (c == '[' || c == ']' || c == '{' || c == '}' || c == ',' || c == ':'){
        return true;
    }
    return false;
}

void Tokenizer::ungetToken() {
    // Sometimes the parser will want to put a token back ("unget" it)
    // so that the **next** call to getToken() will return that same token
    // again, presumably in a more convenient context.
    // When ungetToken() is called, the Tokenizer should make a note of it
    // and return the current token again the next time getToken() is called.



    _hasUngottenToken = true;

}

std::string Tokenizer::readQuotedString() {
    // Read a quoted string, character by character.
    // Return the empty string if the first character is not a "
    // Otherwise, return what's between the initial " and the next " you see.
    // You do not need to worry about escaped quotes -- we promise not to do \"
    // within a quoted string.
    // If you hit the end of the file without ever seeing a closing ",
    // follow the procedure for invalid token described above for getToken,
    // and use the quoted string you've read so far for #2 in that list.

    char c;
    Token token;
    inputStream.get(c);
    while (inputStream.get(c) && c != '"') {
        token.quotedString() += c;
    }
    if (inputStream.eof() && c != '"'){
        std::cerr << errorMessages[E_BAD_TOKEN] << c <<std::endl;
        exit(E_BAD_TOKEN);
    }
    return token.quotedString();
}

