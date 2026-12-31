//
// Created by percy on 20-12-2026.
//

#include "lexer.h"
#include <fstream>
#include <iostream>
#include <sstream>


std::string read_file(std::string const &filename) {
    const std::ifstream file(filename);

    if (!file) {
        std::cerr << "Error: Could not open the file.\n";
        exit(-1);
    }

    std::ostringstream buffer;
    buffer << file.rdbuf();

    return buffer.str();
}


Lexer::Lexer(std::string const &filename) : input(read_file(filename)), index(0) {}

void Lexer::advance() {
    this->index += 1;
}

char Lexer::current() const {
    return this->input[index];
}

char Lexer::consume() {
    return this->input[this->index++];
}

char Lexer::peek() const {
    return this->input[this->index + 1];
}

TokenType create_simple_token(const Token type, const std::string& content) {
    return TokenType{.type = type, .value = content};
}

TokenType Lexer::lex_identifier() {
    std::string value;
    while (isalnum(static_cast<unsigned char>(current())) || current() == '_') {
        value += consume();
    }

    if (value == "let") {
        return create_simple_token(Token::TT_LET, value);
    }
    if (value == "if") {
        return create_simple_token(Token::TT_IF, value);
    }
    if (value == "else") {
        return create_simple_token(Token::TT_ELSE, value);
    }
    if (value == "while") {
        return create_simple_token(Token::TT_WHILE, value);
    }
    if (value == "break") {
        return create_simple_token(Token::TT_BREAK, value);
    }
    if (value == "continue") {
        return create_simple_token(Token::TT_CONTINUE, value);
    }
    if (value == "return") {
        return create_simple_token(Token::TT_RETURN, value);
    }

    return create_simple_token(Token::TT_IDENTIFIER, value);
}

TokenType Lexer::lex_number() {
    std::string value;
    bool seen_dot = false;
    while (isdigit(static_cast<unsigned char>(current())) || (current() == '.' && !seen_dot)) {
        if (current() == '.') seen_dot = true;
        value += consume();
    }
    return create_simple_token(Token::TT_NUMBER_LITERAL, value);
}

std::optional<TokenType> Lexer::lex_string() {
    std::string value;
    consume();

    while (index < input.length() && current() != '"' && current() != '\n') {
        char c = consume();
        if (c == '\\' && index < input.length() && current() != '\n') {
            c = consume();
            switch (c) {
                case 'n': c = '\n'; break;
                case 't': c = '\t'; break;
                case 'r': c = '\r'; break;
                default: break;
            }
        }
        value += c;
    }

    if (index >= input.length() || current() != '"') {
        return std::nullopt;
    }

    consume();
    return create_simple_token(Token::TT_STRING_LITERAL, value);
}

std::vector<TokenType> Lexer::tokenize() {
    std::vector<TokenType> acc;

    auto single = [&](const Token type) {
        acc.push_back(create_simple_token(type, std::string(1, consume())));
    };

    auto one_or_two = [&](const char second, const Token one, const Token two) {
        std::string value(1, consume());
        if (current() == second) {
            value += consume();
            acc.push_back(create_simple_token(two, value));
        }else {
            acc.push_back(create_simple_token(one, value));
        }
    };

    while (index < input.length()) {
        const char c = current();

        switch (c) {
            case ' ': case '\t': case '\n': case '\r': advance(); break;

            case '(': single(Token::TT_LPAREN); break;
            case ')': single(Token::TT_RPAREN); break;
            case '{': single(Token::TT_LBRACE); break;
            case '}': single(Token::TT_RBRACE); break;
            case '[': single(Token::TT_LBRACKET); break;
            case ']': single(Token::TT_RBRACKET); break;
            case ',': single(Token::TT_COMMA); break;
            case ';': single(Token::TT_SEMICOLON); break;
            case '.': single(Token::TT_PERIOD); break;

            case '!': one_or_two('=', Token::TT_NOT, Token::TT_NOT_EQUAL); break;
            case ':': one_or_two(':', Token::TT_COLON, Token::TT_DOUBLE_COLON); break;
            case '=': one_or_two('=', Token::TT_EQUAL, Token::TT_DOUBLE_EQUAL); break;
            case '+': one_or_two('=', Token::TT_PLUS, Token::TT_PLUS_EQUAL); break;
            case '*': one_or_two('=', Token::TT_STAR, Token::TT_STAR_EQUAL); break;
            case '/': one_or_two('=', Token::TT_SLASH, Token::TT_SLASH_EQUAL); break;
            case '%': one_or_two('=', Token::TT_MOD, Token::TT_MOD_EQUAL); break;
            case '>': one_or_two('=', Token::TT_GREATER, Token::TT_GREATER_EQUAL); break;
            case '<': one_or_two('=', Token::TT_LESS, Token::TT_LESS_EQUAL); break;

            case '-': {
                if (peek() == '>') {
                    one_or_two('>', Token::TT_MINUS, Token::TT_ARROW);
                }else {
                    one_or_two('=', Token::TT_MINUS, Token::TT_MINUS_EQUAL);
                }
                break;
            }

            case '"': {
                std::optional<TokenType> t = lex_string();
                if (!t) {
                    std::cerr << "Unterminated string literal" << std::endl;
                    return acc;
                }
                acc.push_back(*t);
                break;
            }

            default: {
                if (isalpha(static_cast<unsigned char>(c)) || c == '_') {
                    acc.push_back(lex_identifier());
                }else if (isdigit(static_cast<unsigned char>(c))) {
                    acc.push_back(lex_number());
                }else {
                    std::cerr << "Invalid token: " << c << std::endl;
                    return acc;
                }
                break;
            }
        }
    }

    acc.push_back(create_simple_token(Token::TT_EOF, ""));
    return acc;
}
