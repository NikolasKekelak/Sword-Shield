#pragma once
#include "../myHeaders.h"

#ifndef SHIELD_TOKENS_H
#define SHIELD_TOKENS_H

#undef EOF

enum TokenType {
    PIPE, OUTPUT_TO, INPUT_FROM,SEMICOLON,BACKSLASH, IDENTIFIER, DIVIDER,SPECIALCHAR,LEFT_PAREN,RIGHT_PAREN, LITERAL_STRING, DIRECTORY,
    COMMAND, ARGUMENT, EQUAL ,VARIABLE,EOF, END_OF_LINE, WHITE_SPACE,
};

class Token {
    string lexeme;
    TokenType type;
    string literal;
    int line;

public:
    Token(string lexeme, TokenType type, string literal, int line) {
        this->lexeme = lexeme;
        this->type = type;
        this->literal = literal;
        this->line = line;
    }

    TokenType getType() {
        return type;
    }
    string getLiteral() {
        return literal;
    }
    void print() {
        cout << left
         << setw(12) << "LEXEME:"
         << setw(15) << lexeme
         << setw(10) << "TOKEN:"
         << setw(10) << type
         << setw(10) << "LITERAL:"
         << setw(15) << literal
         << setw(6)  << "LINE:"
         << line
         << "\n";
    }

    int getLine() {
        return line;
    }
};

#endif //SHIELD_TOKENS_H