cmake_minimum_required(VERSION 4.2)
project(ArcN)

set(CMAKE_CXX_STANDARD 23)

add_executable(ArcN main.cpp
        lexer/lexer.cpp
        lexer/lexer.h
        lexer/token.h
        lexer/token.cpp
        parser/parser.cpp
        parser/parser.h
        ast/ast.h
        eval/eval.cpp
        eval/eval.h)

# Lets main.cpp find example/ regardless of the working directory
target_compile_definitions(ArcN PRIVATE ARCN_SOURCE_DIR="${CMAKE_SOURCE_DIR}")
