cmake_minimum_required(VERSION 4.0)
project(Shield)

set(CMAKE_CXX_STANDARD 20)

add_executable(Shield
        main.cpp
        src/execution.cpp
        src/shield.h
        src/enviroment.cpp
        src/utils.h
        src/myHeaders.h
        src/parsing.cpp
        src/error_handling.cpp
        src/interpreting.cpp
        src/shield_basics.cpp
        src/Command/commandC.h
        src/Tokens/tokens.h
)
