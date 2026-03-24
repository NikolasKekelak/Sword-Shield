#include <bits/stdc++.h>
#include <iostream>
#include <string>
#include <ctime>
#include <pwd.h>
#include <sys/syscall.h>
#include <sys/utsname.h>
#include <unistd.h>

using namespace std;

#undef EOF
enum TokenType {
    PIPE, OUTPUT_TO, INPUT_FROM,SEMICOLON,BACKSLASH, IDENTIFIER, DIVIDER,SPECIALCHAR,LEFT_PAREN,RIGHT_PAREN,
    COMMAND, ARGUMENT, EQUAL ,VARIABLE,EOF, END_OF_LINE
};

enum Error {
    NO_ERROR,VARIABLE_MUST_BE_ASSIGNED, INCOMPLETE_VAR_ASSIGNMENT, UNKNOWN_COMMAND
};
string getTime() {
    long rawTime;

    asm volatile(
        "syscall"
        : "=a"(rawTime)
        : "a"(SYS_time), "D"(0)
        : "rcx", "r11", "memory"
    );

    time_t now = (time_t)rawTime;
    tm* local = localtime(&now);
    if (!local) return "??:??";

    char buffer[6];
    strftime(buffer, sizeof(buffer), "%H:%M", local);
    return string(buffer);
}

string getDeviceName() {
    struct utsname info{};

    long result;
    asm volatile(
        "syscall"
        : "=a"(result)
        : "a"(SYS_uname), "D"(&info)
        : "rcx", "r11", "memory"
    );

    if (result < 0) return "unknown";
    return string(info.nodename);
}

string getUser() {
    long uid;

    asm volatile(
        "syscall"
        : "=a"(uid)
        : "a"(SYS_getuid)
        : "rcx", "r11", "memory"
    );

    passwd* pw = getpwuid((uid_t)uid);
    if (!pw) return "unknown";
    return string(pw->pw_name);
}

// Used by enviroment:
/*
 * PROMPT prompt message
 * TIME   always current time when called
 * NAME   user name
 * DEVICE device name
 * PCHAR  end character for prompt message
 */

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
        cout<<"LEXEME: " << lexeme << " TOKEN: " << type << " LITERAL: " << literal << " LINE: " << line << "\n";
    }
};


void help() {
    cout<<"This is Shield, a simple Shell-like program that will protect your beautiful garden\n";
}

class Shield {
    unordered_map<string, string> enviromentVariables = {{"PROMPT", ">>>"}, {"PCHAR","#"}};
    unordered_set<string> internalCommands = {"env","prompt", "help","stat"};

public:
    Shield() {
        enviromentVariables["NAME"] = getUser();
        enviromentVariables["DEVICE"] = getDeviceName();
    }

    void setVar(string var, string value) {
        enviromentVariables[var] = value;
    }
    string getVar(string var, bool subs = true) {
        update();

        if (!subs)
            return enviromentVariables[var];

        auto tokens = parse(enviromentVariables[var]);
        return substitute(tokens);
    }

    void update() {
        enviromentVariables["TIME"] = getTime();
        //enviromentVariables["NAME"] = getUser();
        //enviromentVariables["DEVICE"] = getDeviceName();
    }

    void printEnv() {
        update();
        for (auto it: enviromentVariables) {
            cout<<it.first<<" = \'"<<it.second<<"\'\n";
        }
    }
    bool isInternalCommand(string command) {
        return internalCommands.find(command) != internalCommands.end();
    }

    int executeInternalCommand(vector<Token> command) {
        int argc = command.size();
        if (command[0].getLiteral() == "env") {
            printEnv();
            return Error::NO_ERROR;
        }
        if (command[0].getLiteral() == "prompt") {
            if (argc>1) {
                setVar("PROMPT", command[1].getLiteral());
                return Error::NO_ERROR;
            }
            cout<<"Set your prompt message: ";
            getline(cin, enviromentVariables["PROMPT"]);
            return Error::NO_ERROR;
        }
    }

    vector<Token> parse(string input) {
        int start = 0, current = 0, line = 1, curToken=0;
        vector<Token> tokens;
        long long inputSize = input.size();

        char currentChar;
        // Reading through entire input

        while (current<inputSize) {
            start = current;
            currentChar = input[current++];
            switch (currentChar) {
                case '|':  tokens.emplace_back("|", PIPE, "|", line); break;
                case '>':  tokens.emplace_back(">", OUTPUT_TO, ">", line); break;
                case '<':  tokens.emplace_back("<", INPUT_FROM, "<", line); break;
                case ';':  tokens.emplace_back(";", SEMICOLON, ";", line); break;
                case '\\': tokens.emplace_back("\\", BACKSLASH, "\\", line); break;
                case '(':  tokens.emplace_back("(", LEFT_PAREN, "(", line); break;
                case ')':  tokens.emplace_back(")", RIGHT_PAREN, ")", line); break;
                case ' ': break;
                case '\n': tokens.emplace_back("END_OF_LINE", END_OF_LINE, "\n" , line); line++; break;
                case '\t': break;
                case '/': tokens.emplace_back("/", DIVIDER, "/", line); break;
                case '$':
                    while (current < inputSize &&
                           (isalnum((unsigned char)input[current]) || input[current] == '_')) {
                        current++;
                    }

                    tokens.emplace_back(
                        input.substr(start, current - start),           // "$VAR"
                        VARIABLE,
                        input.substr(start + 1, current - start - 1),   // "VAR"
                        line
                    );
                    break;
                case '#': while (current<=inputSize && input[current]!='\n') current++; break;
                case '=': tokens.emplace_back("=", EQUAL, "", line); break;
                case '\'':
                    while (current < inputSize && input[current] != '\'') current++; current++;
                    tokens.emplace_back(
                        input.substr(start, current-start),
                        IDENTIFIER,
                        input.substr(start+1, current-start-2) , line);
                    break;
                default:
                    if (!isalnum(currentChar) || input[current] == '_'){
                        tokens.emplace_back(currentChar+"", SPECIALCHAR, currentChar+"", line);
                }
                    while (current < inputSize &&
                           (isalnum(input[current]) || input[current] == '_')) {
                        current++;
                    }
                    tokens.emplace_back(
                        input.substr(start, current-start),
                        IDENTIFIER,
                        input.substr(start, current-start) , line);
                    break;
            }
        }
        return tokens;
    }

    int execute(vector<Token>& command) {
        int argc = command.size();
        if (command[0].getType() == VARIABLE) {
            if (argc>1 && command[1].getType() == EQUAL) {
                if (argc>2 && command[2].getType() == IDENTIFIER) {
                    setVar(command[0].getLiteral(), command[2].getLiteral());
                    return Error::NO_ERROR;
                }
                if (argc>2 && command[2].getType() == VARIABLE) {
                    setVar(command[0].getLiteral(), getVar(command[2].getLiteral()));
                    return Error::NO_ERROR;
                }
                return Error::INCOMPLETE_VAR_ASSIGNMENT;
            }
            return Error::VARIABLE_MUST_BE_ASSIGNED;
        }

        if (command[0].getType() == IDENTIFIER) {
            if (isInternalCommand(command[0].getLiteral())) {
                return executeInternalCommand(command);
            }
        }
        return Error::UNKNOWN_COMMAND;

    }

    void handleError(Error error, vector<Token>& command) {
        switch (error) {
            case NO_ERROR: cout<<"No error\n"; break;
            case VARIABLE_MUST_BE_ASSIGNED: cout<<"Variable: "<<command[0].getLiteral()<<" must be assigned\n"; break;
            case INCOMPLETE_VAR_ASSIGNMENT: cout<<"Incomplete variable assignment for: " << command[0].getLiteral() <<"\n"; break;
            case UNKNOWN_COMMAND: cout<<"Unknown command\n"<<command[0].getLiteral(); break;
        }
    }

    // Interprets tokenized text
    void interpret(vector<Token> tokens) {
        int size = tokens.size();

        // Separating commands from each other
        for (int i = 0; i < size; i++) {
            vector<Token> command;
            command.push_back(tokens[i]);
            while (i<size) {
                i++;
                if (tokens[i].getType() == SEMICOLON || tokens[i].getType() == END_OF_LINE || tokens[i].getType() == EOF) {
                    break;
                }
                command.push_back(tokens[i]);
            }
            int result = execute(command);
            handleError((Error)result, command);
        }

    }

    string substitute(vector<Token> tokens) {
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

    void run() {
        string str;
        while (true) {
            cout<<getVar("PROMPT")<<" ";
            getline(cin, str);
            auto tokens = parse(str+"\n");

            if (getVar("DEBUG",false) == "true")
                for (auto it: tokens)
                    it.print();

            interpret(tokens);
        }
        cout<<"Exiting...";
    }
};

int main(int argc, char const *argv[]){
    if (argc>1) {
        if (string(argv[1]) == "-h" || string(argv[1]) == "--help") {
            help();
            return 0;
        }
    }
    Shield shield;
    shield.run();

    return 0;
}
