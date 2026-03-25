#include <string>
#include "src/shield.h"

using namespace std;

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
