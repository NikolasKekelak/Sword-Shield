#include "shield.h"

void Shield::handleError(Error error, Command& command) {

    if (command.getLine() != 1) {
        cout<< "Error at line: "<<command.getLine()<< " |";
    }
    switch (error) {
        case NO_ERROR: cout<<"No error\n"; break;
        case VARIABLE_MUST_BE_ASSIGNED: cout<<"Variable: "<<command.getName()<<" must be assigned\n"; break;
        case INCOMPLETE_VAR_ASSIGNMENT: cout<<"Incomplete variable assignment for: " << command.getName() <<"\n"; break;
        case UNKNOWN_COMMAND: cout<<"Unknown command: "<<command.getName()<<"\n"; break;
        case INSUFFICIENT_ARGUMENT_COUNT: cout<<"Insufficient argument count  for: "<<command.getName()<<"\n"; break;
    }
}
