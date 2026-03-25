#pragma once

#include "../myHeaders.h""
#include "../Tokens/tokens.h"

#ifndef SHIELD_COMMANDC_H
#define SHIELD_COMMANDC_H

class Command
{
    Token main;
    vector<Token> arguments;
    int line;

public:
    Command(Token main) : main(main) {
        line = main.getLine();
    }

    void addArgument(Token argument) {
        arguments.push_back(argument);
    }
    string getName() {return main.getLiteral();}
    int getLine() {return line;}
    int getArgc() {return arguments.size();}
    TokenType getMainType() {return main.getType();}
    string getLiteral( int index) {
        if (index==0)
            return main.getLiteral();
        return arguments[index-1].getLiteral();
    }
    TokenType getArgType(int index) {
        return arguments[index].getType();
    }
    void print() {
        cout << left
         << setw(5) << line
         << setw(12) << "NAME: |"
         << setw(15) << getName()
         << setw(10) << "ARGUMENTS:";
        for (auto it: arguments)
            cout << " " << it.getLiteral();
        cout << "\n";
    }
};


#endif //SHIELD_COMMANDC_H