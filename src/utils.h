#pragma once
#include "myHeaders.h"

#ifndef SHIELD_UTILS_H
#define SHIELD_UTILS_H

inline void help() {
    cout<<"This is Shield, a simple Shell-like program that will protect your beautiful garden\n";
}

inline string getTime() {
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

inline string getDeviceName() {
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

inline string getUser() {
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

inline string readFileToString(const string& filename) {
    ifstream file(filename);

    if (!file.is_open()) {
        throw runtime_error("Failed to open file: " + filename);
    }

    ostringstream buffer;
    buffer << file.rdbuf();

    return buffer.str();
}


#endif //SHIELD_UTILS_H