#include "myHeaders.h"
#include "utils.h"

#ifndef SHIELD_SHIELD_H
#define SHIELD_SHIELD_H


#undef EOF

enum TokenType {
    PIPE, OUTPUT_TO, INPUT_FROM,SEMICOLON,BACKSLASH, IDENTIFIER, DIVIDER,SPECIALCHAR,LEFT_PAREN,RIGHT_PAREN, LITERAL_STRING, DIRECTORY,
    COMMAND, ARGUMENT, EQUAL ,VARIABLE,EOF, END_OF_LINE, WHITE_SPACE,
};

enum Error {
    NO_ERROR,VARIABLE_MUST_BE_ASSIGNED, INCOMPLETE_VAR_ASSIGNMENT, UNKNOWN_COMMAND, INSUFFICIENT_ARGUMENT_COUNT,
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


class Command {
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

class Shield {
    unordered_map<string, string> enviromentVariables;
    unordered_set<string> internalCommands = {"env","prompt", "help","stat", "debug", "echo", "substitute"};
public:

    Shield() {
        enviromentVariables["NAME"] = getUser();
        enviromentVariables["DEVICE"] = getDeviceName();
    }
    //Enviroment variables handling
    void setVar(string var, string value);
    string getVar(string var, bool subs );
    void update();
    void printEnv();

    //Command execution
    Error execute(Command& command);
    Error execute(vector<Command>& commands);
    bool isInternalCommand(string command);
    Error executeInternalCommand(Command& command);


    // Parsing and tokenizing text from raw input
    vector<Token> parse(string input);

    //Error handling
    void handleError(Error error, Command& command);


    // Interpreter , turning token stream into executable commands
    vector<Command> interpret(vector<Token> tokens);


    // UNSORTED STUFF FOR NOW
    string substitute(vector<Token> tokens);
    void run();
    void run(string& str);
    void loadConfig();
};


#endif //SHIELD_SHIELD_H
