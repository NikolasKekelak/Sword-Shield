#include "myHeaders.h"
#include "shield.h"

Error Shield::execute(Command& command) {
    string name = command.getName();
    TokenType type = command.getMainType();
    int argc = command.getArgc();

    if (isInternalCommand(name)) {
        return executeInternalCommand(command);
    }

    if (type == VARIABLE) {
        if (argc == 0) cout<<getVar(name, false)<<"\n";
        else if (argc > 1 && command.getArgType(0) == EQUAL) {
            if (command.getArgType(1 )== VARIABLE)
                setVar(command.getLiteral(0), getVar(command.getLiteral(2), false));
            if (command.getArgType(1 )== IDENTIFIER)
                setVar(command.getLiteral(0), command.getLiteral(2));
            if (command.getArgType(1 )== LITERAL_STRING)
                setVar(command.getLiteral(0), command.getLiteral(2));
        }
        else return Error::INCOMPLETE_VAR_ASSIGNMENT;
        return Error::NO_ERROR;
    }

    return Error::UNKNOWN_COMMAND;


}

Error Shield::execute(vector<Command>& commands) {
    for (auto it: commands) {
        Error error = execute(it);
        if (error != Error::NO_ERROR)
            handleError(error, it);
    }
    return Error::NO_ERROR;
}

bool Shield::isInternalCommand(string command) {
    return internalCommands.find(command) != internalCommands.end();
}

Error Shield::executeInternalCommand(Command& command) {
    int argc = command.getArgc();
    string name = command.getName();
    if (name == "env") printEnv();

    if (name == "prompt") {
        if (argc>0) setVar("PROMPT", command.getLiteral(1));
        else {
            cout<<"Set your prompt message: ";
            getline(cin, enviromentVariables["PROMPT"]);
        }
    }
    else if (name == "help") help();
    else if (name == "debug") {
        if (argc>0) {
            if (command.getLiteral(1) == "on")
                setVar("DEBUG", "true");
            else if (command.getLiteral(1) == "off")
                setVar("DEBUG", "false");
        }
        else return Error::INSUFFICIENT_ARGUMENT_COUNT;
    }

    if (name == "echo") {
        if (getVar("DEBUG", false) == "true")
            cout << "Echoing: ";
        for (int i = 0; i <argc; i++) {
            if (command.getArgType(i) == IDENTIFIER)
                cout << substitute(parse(command.getLiteral(i+1)))<<" ";
            if (command.getArgType(i) == LITERAL_STRING)
                cout << command.getLiteral(i+1)<<" ";
            if (command.getArgType(i) == VARIABLE)
                cout << getVar(command.getLiteral(i+1
                    ), false)<<" ";
        }
        cout << "\n";

    }
    if (name == "substitute") {
        cout<<substitute(parse(command.getLiteral(1)))<<"\n";
    }

    return Error::NO_ERROR;

}