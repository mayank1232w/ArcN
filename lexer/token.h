//
// Created by percy on 20-12-2026.
//

#ifndef ARCN_TOKEN_H
#define ARCN_TOKEN_H

#include <string>
#include <vector>

enum class Token {
    TT_IDENTIFIER,
    TT_STRING_LITERAL,
    TT_NUMBER_LITERAL,

    TT_COLON,
    TT_COMMA,
    TT_LPAREN,
    TT_RPAREN,
    TT_SEMICOLON,
    TT_DOUBLE_COLON,

    TT_LBRACE,
    TT_RBRACE,

    TT_LBRACKET,
    TT_RBRACKET,

    TT_PLUS,
    TT_PLUS_EQUAL,
    TT_MINUS,
    TT_MINUS_EQUAL,
    TT_STAR,
    TT_STAR_EQUAL,
    TT_SLASH,
    TT_SLASH_EQUAL,
    TT_PERIOD,
    TT_MOD,
    TT_MOD_EQUAL,
    TT_NOT,
    TT_NOT_EQUAL,

    TT_EQUAL,
    TT_DOUBLE_EQUAL,
    TT_GREATER,
    TT_LESS,
    TT_GREATER_EQUAL,
    TT_LESS_EQUAL,

    TT_ARROW,

    TT_LET,
    TT_IF,
    TT_ELSE,
    TT_WHILE,
    TT_BREAK,
    TT_CONTINUE,
    TT_RETURN,

    TT_EOF
};

struct TokenType {
    Token type;
    std::string value;
};

std::string token_name(Token type);
void print_tokens(const std::vector<TokenType>& tokens);

#endif //ARCN_TOKEN_H