#include "myHeaders.h"
#include "shield.h"


vector<Command> Shield::interpret(vector<Token> tokens) {
    int size = tokens.size();

    vector<Command> commands;
    // Separating commands from each other
    if (getVar("DEBUG",false) == "true") printf("COMMANDS: \n");
    for (int i = 0; i < size; i++) {
        switch (tokens[i].getType()) {
            case END_OF_LINE:
            case SEMICOLON:
            case WHITE_SPACE: continue;
            case EOF: return commands;

        }

        Command command(tokens[i]);
        while (i<size) {
            i++;
            if (tokens[i].getType() == SEMICOLON || tokens[i].getType() == END_OF_LINE || tokens[i].getType() == EOF) {
                break;
            }
            if (tokens[i].getType() == WHITE_SPACE) continue;
            command.addArgument(tokens[i]);
        }
        if (getVar("DEBUG",false) == "true") command.print();
        commands.push_back(command);
    }

    return commands;
}