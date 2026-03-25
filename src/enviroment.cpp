#include "shield.h"
#include "utils.h"

void Shield::setVar(string var, string value) {
    enviromentVariables[var] = value;
}
string Shield::getVar(string var, bool subs = true) {
    update();

    if (!subs)
        return enviromentVariables[var];

    auto tokens = parse(enviromentVariables[var]);
    return substitute(tokens);
}
void Shield::update() {
    enviromentVariables["TIME"] = getTime();
    char *cwd = getcwd(NULL, 0);
    if (cwd) {
        enviromentVariables["DIR"] = string(cwd);
        free(cwd);
    }

}
void Shield::printEnv() {
    update();
    for (auto it: enviromentVariables) {
        cout<<it.first<<" = \'"<<it.second<<"\'\n";
    }
}