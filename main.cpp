#include <bits/stdc++.h>
#include <iostream>
#include <string>
#include <ctime>
#include <pwd.h>
#include <sys/syscall.h>
#include <sys/utsname.h>
#include <unistd.h>
#include <iomanip>

using namespace std;

#undef EOF
enum TokenType {
    PIPE, OUTPUT_TO, INPUT_FROM,SEMICOLON,BACKSLASH, IDENTIFIER, DIVIDER,SPECIALCHAR,LEFT_PAREN,RIGHT_PAREN, LITERAL_STRING, DIRECTORY,
    COMMAND, ARGUMENT, EQUAL ,VARIABLE,EOF, END_OF_LINE, WHITE_SPACE,
};

enum Error {
    NO_ERROR,VARIABLE_MUST_BE_ASSIGNED, INCOMPLETE_VAR_ASSIGNMENT, UNKNOWN_COMMAND, INSUFFICIENT_ARGUMENT_COUNT,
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

string readFileToString(const string& filename) {
    ifstream file(filename);

    if (!file.is_open()) {
        throw runtime_error("Failed to open file: " + filename);
    }

    ostringstream buffer;
    buffer << file.rdbuf();

    return buffer.str();
}

// Used by enviroment:
/*
 * PROMPT prompt message
 * TIME   always current time when called
 * NAME   user name
 * DEVICE device name
 * PCHAR  end character for prompt message
 * DEBUG  value either true or false, true for debugmode is on
 * DIR    current working directory
 * CONF_FILE where config can be found
 * ENV_FILE  where env file lies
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


void help() {
    cout<<"This is Shield, a simple Shell-like program that will protect your beautiful garden\n";
}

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
    unordered_map<string, string> enviromentVariables = {{"PROMPT", ">>>"}, {"PCHAR","#"}};
    unordered_set<string> internalCommands = {"env","prompt", "help","stat", "debug", "echo", "substitute"};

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
        char *cwd = getcwd(NULL, 0);
        if (cwd) {
            enviromentVariables["DIR"] = string(cwd);
            free(cwd);
        }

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

    Error executeInternalCommand(Command& command) {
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

        if (getVar("DEBUG", false) == "true") {
            cout << " Flushed arguments: TO BE ADDED :D \n";
        }
        return Error::NO_ERROR;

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
                case '\\': tokens.emplace_back("\\", BACKSLASH, "\n", line); break;
                case '(':  tokens.emplace_back("(", LEFT_PAREN, "(", line); break;
                case ')':  tokens.emplace_back(")", RIGHT_PAREN, ")", line); break;
                case ' ': while (input[current]==' ')current++; tokens.emplace_back(" ", WHITE_SPACE, " ", line); break;
                case '\n': tokens.emplace_back("END_OF_LINE", END_OF_LINE, "\\n" , line); line++; break;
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
                case '=': tokens.emplace_back("=", EQUAL, "=", line); break;

                case '\"':
                    while (current < inputSize && input[current] != '\"') current++; current++;
                    tokens.emplace_back(
                        input.substr(start, current-start),
                        IDENTIFIER,
                        input.substr(start+1, current-start-2) , line);
                    break;

                case '\'':
                    while (current < inputSize && input[current] != '\'') current++; current++;
                    tokens.emplace_back(
                        input.substr(start, current-start),
                        LITERAL_STRING,
                        input.substr(start, current-start) , line);
                    break;

                case '~':
                case '.':
                    while (current < inputSize &&  input[current] != ' ' && input[current] != '\n')
                        current++;

                    tokens.emplace_back(
                        input.substr(start, current-start),
                        DIRECTORY,
                        input.substr(start, current-start) , line);
                    break;

                default:
                    if (!isalnum((unsigned char)currentChar)) {
                        tokens.emplace_back(
                            string(1, currentChar),
                            SPECIALCHAR,
                            string(1, currentChar),

                            line
                        );
                        break;
                    }
                    while (current < inputSize &&
                           (isalnum(input[current]) ||
                            input[current] == '_')  ||
                            input[current] == '-'   ) {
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

    void handleError(Error error, Command& command) {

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

    Error execute(Command& command) {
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

    Error execute(vector<Command>& commands) {
        for (auto it: commands) {
            Error error = execute(it);
            if (error != Error::NO_ERROR)
                handleError(error, it);
        }
        return Error::NO_ERROR;
    }

    // Interprets tokenized text
    vector<Command> interpret(vector<Token> tokens) {
        int size = tokens.size();
        vector<Command> commands;
        // Separating commands from each other
        if (getVar("DEBUG",false) == "true") printf("COMMANDS: \n");
        for (int i = 0; i < size; i++) {
            if (tokens[i].getType()==END_OF_LINE)
                continue;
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
            if (getVar("DEBUG", false ) == "true")
                cout<<"|DEBUG| ";
            cout<<getVar("PROMPT")<<" ";
            getline(cin, str);
            auto tokens = parse(str+"\n");

            if (getVar("DEBUG",false) == "true") {
                printf("TOKENIZED INPUT: \n");
                for (auto it: tokens)
                    it.print();
            }

            auto commands = interpret(tokens);
            int result = execute(commands);
        }
        cout<<"Exiting...";
    }

    void run(string& str) {
        auto tokens = parse(str);
        auto commands = interpret(tokens);
        execute(commands);
    }

    void loadConfig() {
        string config = readFileToString("../shield.conf");
        auto tokens = parse(config);
        auto commands = interpret(tokens);
        execute(commands);
    }
};


int main(int argc, char const *argv[]){
    Shield shield;
    shield.loadConfig();
    if (argc>1) {
        if (string(argv[1]) == "-h" || string(argv[1]) == "--help") {
            help();
            return 0;
        }
        if (string(argv[1]) == "-v" || string(argv[1]) == "--debug") {
            shield.setVar("DEBUG", "true");
        }
        else {
            string str = readFileToString(argv[1]);
            shield.run(str);
        }
    }
    if (argc == 1)
        shield.run();

    return 0;
}
