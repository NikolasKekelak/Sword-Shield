#include "myHeaders.h"
#include "utils.h"
#include "Tokens/tokens.h"
#include "Command/commandC.h"

#ifndef SHIELD_SHIELD_H
#define SHIELD_SHIELD_H



enum Error {
    NO_ERROR,VARIABLE_MUST_BE_ASSIGNED, INCOMPLETE_VAR_ASSIGNMENT, UNKNOWN_COMMAND, INSUFFICIENT_ARGUMENT_COUNT,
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
