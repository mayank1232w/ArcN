#include <exception>
#include <iostream>

#include "lexer/lexer.h"
#include "parser/parser.h"

int main(const int argc, char** argv) {
    Lexer lexer(argc > 1 ? argv[1] : ARCN_SOURCE_DIR "/example/next/02_strings_done.an");
    const std::vector<TokenType> tokens = lexer.tokenize();


    if (tokens.empty() || tokens.back().type != Token::TT_EOF) {
        return 1;
    }

    try {
        Parser parser(tokens);
        const Expr e = parser.parseExpression();
        parser.expect(Token::TT_EOF, "end of file");
        print_parser(e);
    } catch (const std::exception& error) {
        std::cerr << "Error: " << error.what() << std::endl;
        return 1;
    }
}

