#pragma once

static const char *cmakeTemplate = R"(cmake_minimum_required(VERSION 3.10)
project(@NAME@ LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

add_executable(@NAME@ src/main.cpp)
target_include_directories(@NAME@ PRIVATE include)
)";

static const char *mainTemplate = R"(#include <iostream>

int main() {
    std::cout << "Hello World!" << std::endl;
    return 0;
}
)";
