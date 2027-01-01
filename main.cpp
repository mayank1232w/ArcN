#include <exception>
#include <iostream>

#include "eval/eval.h"
#include "lexer/lexer.h"
#include "parser/parser.h"

int main(const int argc, char** argv) {
    Lexer lexer(argc > 1 ? argv[1] : ARCN_SOURCE_DIR "/example/next/10_recursion.an");
    const std::vector<TokenType> tokens = lexer.tokenize();


    if (tokens.empty() || tokens.back().type != Token::TT_EOF) {
        return 1;
    }

    try {
        Parser parser(tokens);
        const std::vector<Stmt> program = parser.parseProgram();

        for (const Stmt& stmt : program) {
            print_stmt(stmt);
        }

        Env env;
        for (const Stmt& stmt : program) {
            exec(stmt, env);
        }

    } catch (const std::exception& error) {
        std::cerr << "Error: " << error.what() << std::endl;
        return 1;
    }
}