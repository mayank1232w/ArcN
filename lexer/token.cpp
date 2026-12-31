#include "token.h"

#include <iomanip>
#include <iostream>

std::string token_name(const Token type) {
    switch (type) {
        case Token::TT_IDENTIFIER: return "TT_IDENTIFIER";
        case Token::TT_STRING_LITERAL: return "TT_STRING_LITERAL";
        case Token::TT_NUMBER_LITERAL: return "TT_NUMBER_LITERAL";
        case Token::TT_COLON: return "TT_COLON";
        case Token::TT_COMMA: return "TT_COMMA";
        case Token::TT_LPAREN: return "TT_LPAREN";
        case Token::TT_RPAREN: return "TT_RPAREN";
        case Token::TT_SEMICOLON: return "TT_SEMICOLON";
        case Token::TT_DOUBLE_COLON: return "TT_DOUBLE_COLON";
        case Token::TT_LBRACE: return "TT_LBRACE";
        case Token::TT_RBRACE: return "TT_RBRACE";
        case Token::TT_LBRACKET: return "TT_LBRACKET";
        case Token::TT_RBRACKET: return "TT_RBRACKET";
        case Token::TT_PLUS: return "TT_PLUS";
        case Token::TT_PLUS_EQUAL: return "TT_PLUS_EQUAL";
        case Token::TT_MINUS: return "TT_MINUS";
        case Token::TT_MINUS_EQUAL: return "TT_MINUS_EQUAL";
        case Token::TT_STAR: return "TT_STAR";
        case Token::TT_STAR_EQUAL: return "TT_STAR_EQUAL";
        case Token::TT_SLASH: return "TT_SLASH";
        case Token::TT_SLASH_EQUAL: return "TT_SLASH_EQUAL";
        case Token::TT_PERIOD: return "TT_PERIOD";
        case Token::TT_MOD: return "TT_MOD";
        case Token::TT_MOD_EQUAL: return "TT_MOD_EQUAL";
        case Token::TT_EQUAL: return "TT_EQUAL";
        case Token::TT_DOUBLE_EQUAL: return "TT_DOUBLE_EQUAL";
        case Token::TT_GREATER: return "TT_GREATER";
        case Token::TT_LESS: return "TT_LESS";
        case Token::TT_GREATER_EQUAL: return "TT_GREATER_EQUAL";
        case Token::TT_LESS_EQUAL: return "TT_LESS_EQUAL";
        case Token::TT_ARROW: return "TT_ARROW";
        case Token::TT_EOF: return "TT_EOF";
        case Token::TT_NOT: return "TT_NOT";
        case Token::TT_NOT_EQUAL: return "TT_NOTEQUAL";
        case Token::TT_LET: return "TT_LET";
        case Token::TT_ELSE: return "TT_ELSE";
        case Token::TT_IF: return "TT_IF";
        case Token::TT_WHILE: return "TT_WHILE";
        case Token::TT_BREAK: return "TT_BREAK";
        case Token::TT_CONTINUE: return "TT_CONTINUE";
        case Token::TT_RETURN: return "TT_RETURN";
    }
    return "UNKNOWN";
}

void print_tokens(const std::vector<TokenType>& tokens) {
    for (const auto&[type, value] : tokens) {
        std::cout << std::left << std::setw(20) << token_name(type) << value << '\n';
    }
}
