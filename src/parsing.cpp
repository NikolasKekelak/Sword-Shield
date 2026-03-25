#include "myHeaders.h"
#include "shield.h"

vector<Token> Shield::parse(string input) {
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

        if (getVar("DEBUG",false) == "true") {
            printf("TOKENIZED INPUT: \n");
            for (auto it: tokens)
                it.print();
        }
        return tokens;
    }
