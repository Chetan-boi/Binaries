cmake_minimum_required(VERSION 3.10)
project(Cnew VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(Cnew src/main.cpp)

target_include_directories(Cnew PRIVATE include)
target_compile_definitions(Cnew PRIVATE CNEW_VERSION="${PROJECT_VERSION}")
