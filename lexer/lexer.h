//
// Created by percy on 20-12-2026.
//

#ifndef ARCN_LEXER_H
#define ARCN_LEXER_H

#include <cstdint>
#include <optional>
#include <string>
#include <vector>

#include "token.h"

struct Lexer {
    Lexer(std::string const &filename);
    std::string input;
    uint32_t index;

    void advance();
    char consume();
    [[nodiscard]] char current() const;
    [[nodiscard]] char peek() const;

    TokenType lex_identifier();
    TokenType lex_number();
    std::optional<TokenType> lex_string(); // empty if the string is unterminated
    std::vector<TokenType> tokenize();
};

#endif //ARCN_LEXER_H