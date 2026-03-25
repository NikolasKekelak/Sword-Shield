#include "shield.h"
#include "myHeaders.h"

string Shield::substitute(vector<Token> tokens) {
    string result = "";
    for (auto it: tokens) {
        if (it.getType() == VARIABLE) {
            result += getVar(it.getLiteral(), false);
        } else {
            result += it.getLiteral();
        }
    }
    return result;
}

void Shield::run() {
    string str;
    while (true) {
        if (getVar("DEBUG", false ) == "true")
            cout<<"|DEBUG| ";
        cout<<getVar("PROMPT", true)<<" ";

        getline(cin, str);
        auto tokens = parse(str+"\n");

        auto commands = interpret(tokens);
        int result = execute(commands);
    }
    cout<<"Exiting...";
}

void Shield::run(string& str) {
    auto tokens = parse(str);
    auto commands = interpret(tokens);
    execute(commands);
}

void Shield::loadConfig() {
    string config = readFileToString("../shield.conf");
    auto tokens = parse(config);
    auto commands = interpret(tokens);
    execute(commands);
}