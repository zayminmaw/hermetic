cmake_minimum_required(VERSION 3.25)
project(hermetic CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(hermetic src/main.cpp)