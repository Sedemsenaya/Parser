//
// Created by Ali Kooshesh on 10/4/23.
//
#include <stack>
#include <cassert>
#include <iostream>
#include "Parser.hpp"
#include "constants.hpp"

std::map<std::string, std::vector<std::string>> Parser::parseJSONObject() {

    Token token = tokenizer.getToken();
    if (!token.isOpenBrace()) {
        std::cerr << "(Parser::parseJSONObject), " << errorMessages[E_EXPECTED_OPEN_BRACE] << token.symbol() << std::endl;
        exit(E_EXPECTED_OPEN_BRACE);
    }

    while (!token.eof() && !token.isCloseBrace()) {
        token = tokenizer.getToken();

        if (token.isQuotedString()) {
            tokenizer.ungetToken();
            auto [key, value] = parseKeyValuePair();
            if (jsonObject.find(key) != jsonObject.end()) {
                std::cerr << "(Parser::parseJSONObject), " << errorMessages[E_DUPLICATE_KEYS] << key << std::endl;
                exit(E_DUPLICATE_KEYS);
            }
            jsonObject[key] = value;

        }
        else if (token.isComma())
        {
            token = tokenizer.getToken();
            if (!token.isQuotedString()) {
                std::cerr << "(Parser::parseJSONObject), " << errorMessages[E_COMMA_AFTER_LAST_ITEM] << token.symbol() << std::endl;
                exit(E_COMMA_AFTER_LAST_ITEM);
            }
            else
            {
                tokenizer.ungetToken();
                continue;
            }

        }
        else if (token.isCloseBrace()) {
            break;
        }

    }

//    if (!token.isCloseBrace()) {
//        std::cerr << "(Parser::parseJSONObject), " << errorMessages[E_EXPECTED_CLOSE_BRACE] << token.symbol() << std::endl;
//        exit(E_EXPECTED_CLOSE_BRACE);
//    }

    token = tokenizer.getToken();
    if (!token.eof() ) {
        std::cerr << "(Parser::parseJSONObject), " << errorMessages[E_EXPECTED_EOF] << token.symbol() << std::endl;
        exit(E_EXPECTED_EOF);
    }

    return jsonObject;
}

std::tuple<std::string, std::vector<std::string>> Parser::parseKeyValuePair() {
    std::vector<std::string> values;
    std::string keys;


    Token token = tokenizer.getToken();

    if (!token.isQuotedString()) {
        std::cerr << "(Parser::parseKeyValuePair), " << errorMessages[E_EXPECTED_KEY] << token.symbol() << std::endl;
        exit(E_EXPECTED_KEY);
    }

    keys = token.quotedString();

    token = tokenizer.getToken();
    if (!token.isColon()) {
        std::cerr << "(Parser::parseKeyValuePair), " << errorMessages[E_EXPECTED_COLON] << token.symbol() << std::endl;
        exit(E_EXPECTED_COLON);
    }

    token = tokenizer.getToken();
    if (!token.isOpenSquareBracket()) {
        std::cerr << "(Parser::parseKeyValuePair), " << errorMessages[E_EXPECTED_OPEN_BRACKET] << token.symbol() << std::endl;
        exit(E_EXPECTED_OPEN_BRACKET);
    }

    token = tokenizer.getToken();

    while (!token.eof() && !token.isCloseSquareBracket()) {

        if (token.isQuotedString()) {
            values.push_back(token.quotedString());
        }

        else if (token.isComma()) {
             // Continue with the next value.
            token = tokenizer.getToken();
            if (!token.isQuotedString()) {
                std::cerr << "(Parser::parseKeyValuePair), " << errorMessages[E_EXPECTED_VALUE] << token.symbol() << std::endl;
                exit(E_EXPECTED_VALUE);
            }
            // If it's a valid value after the comma, continue
            values.push_back(token.quotedString());
        } else if (token.isCloseSquareBracket()) {
            return std::make_tuple(keys, values);
        } else {
            std::cerr << "(Parser::parseKeyValuePair), " << errorMessages[E_EXPECTED_VALUE] << token.symbol() << std::endl;
            exit(E_EXPECTED_VALUE);
        }
        token = tokenizer.getToken();
    }

    if (!token.isCloseSquareBracket()) {
        std::cerr << "(Parser::parseKeyValuePair), " << errorMessages[E_EXPECTED_CLOSE_BRACKET] << token.symbol() << std::endl;
        exit(E_EXPECTED_CLOSE_BRACKET);
    }
    if (!token.isComma()) {
        token = tokenizer.getToken();
        if (token.isComma()) {
            tokenizer.ungetToken();
            return std::make_tuple(keys, values);
        }
        if (token.isCloseBrace()) {
            tokenizer.ungetToken();
            return std::make_tuple(keys, values);
        }
        else {
            std::cerr << "(Parser::parseKeyValuePair), " << errorMessages[E_EXPECTED_COMMA] << token.symbol()
                      << std::endl;
            exit(E_EXPECTED_COMMA);
        }
    }
    else {
        return std::make_tuple(keys, values);
    }


}
