#include <exception>
#include <iostream>

#include "lexer/lexer.h"
#include "parser/parser.h"

int main(int argc, char** argv) {
    // Run a given file, like: ArcN example/now/calls.an
    Lexer lexer(argc > 1 ? argv[1] : ARCN_SOURCE_DIR "/example/next/01_negative.an");
    std::vector<TokenType> tokens = lexer.tokenize();

    // The lexer only adds TT_EOF if it read the whole file, and has already printed the error if not
    if (tokens.empty() || tokens.back().type != Token::TT_EOF) {
        return 1;
    }

    try {
        Parser parser(tokens);
        Expr e = parser.parseExpression();
        parser.expect(Token::TT_EOF, "end of file");
        print_parser(e);
    } catch (const std::exception& error) {
        std::cerr << "Error: " << error.what() << std::endl;
        return 1;
    }
}

