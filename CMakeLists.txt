cmake_minimum_required(VERSION 3.20)
project(minisqlpp-compiler LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_library(minisqlpp STATIC
    token.cpp
    lexer.cpp
    parser.cpp
    ast.cpp
    symbol_table.cpp
    semantic.cpp
    ir.cpp
    optimizer.cpp
    explain.cpp
    backends.cpp
)

add_executable(minisqlppc main.cpp)
target_link_libraries(minisqlppc minisqlpp)
