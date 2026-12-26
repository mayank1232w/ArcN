//
// Created by percy on 20-12-2026.
//

#include "parser.h"

#include <stdexcept>

Parser::Parser(std::vector<TokenType> tokens) {
    this->tokens = std::move(tokens);
    this->index = 0;
}

const TokenType& Parser::current() const {
    return this->tokens[this->index];
}

const TokenType& Parser::peek() const {
    return this->tokens[this->index + 1];
}

bool Parser::match(const Token t) const {
    return current().type == t;
}

void Parser::advance() {
    this->index++;
}

void Parser::expect(const Token type, const std::string& what) {
    if (!match(type)) {
        throw std::runtime_error("Expected " + what);
    }
    advance();
}

static Expr makeBinary(Expr left, const Token op, Expr right) {
    return Expr{BinaryExpr{std::make_unique<Expr>(std::move(left)), std::make_unique<Expr>(std::move(right)), op}};
}

Expr Parser::parsePrimary() {
    // Numbers are parsed here
    if (match(Token::TT_NUMBER_LITERAL)) {
        const std::string value = current().value;
        advance();

        if (value.find_first_of(".eE") != std::string::npos) {
            return Expr{
                NumericLiteral{std::stod(value)}
            };
        }

        return Expr{
            NumericLiteral{std::stoi(value)}
        };
    }

    // Identifiers and function calls are parsed here
    if (match(Token::TT_IDENTIFIER)) {
        const std::string value = current().value;
        advance();

        if (!match(Token::TT_LPAREN)) {
            return Expr{VariableExpr{value}};
        }

        advance();

        std::vector<Expr> args;
        if (!match(Token::TT_RPAREN)) {
            args.push_back(parseExpression());
            while (match(Token::TT_COMMA)) {
                advance();
                args.push_back(parseExpression());
            }
        }

        expect(Token::TT_RPAREN, "')'");

        return Expr{CallExpr{value, std::move(args)}};
    }
    // String literals are parsed here
    if (match(Token::TT_STRING_LITERAL)) {
        const std::string value = current().value;
        advance();
        return Expr{StringLiteral{value}};
    }

    // Parenthesized expression are parsed here
    if (match(Token::TT_LPAREN)) {
        advance();
        Expr expr = parseExpression();
        expect(Token::TT_RPAREN, "')'");
        return expr;
    }

    throw std::runtime_error("Expected a value, got '" + current().value + "'");
}

Expr Parser::parseUnary() {
    if (match(Token::TT_NOT) || match(Token::TT_MINUS)) {
        const Token op = current().type;
        advance();
        return Expr{UnaryExpr{op, std::make_unique<Expr>(parseUnary())}};
    }

    return parsePrimary();
}

Expr Parser::parseTerm() {
    Expr left = parseUnary();
    while (match(Token::TT_STAR) || match(Token::TT_SLASH) || match(Token::TT_MOD)) {
        const Token op = current().type;
        advance();
        left = makeBinary(std::move(left), op, parseUnary());
    }

    return left;
}

Expr Parser::parseAdditive() {
    Expr left = parseTerm();
    while (match(Token::TT_MINUS) || match(Token::TT_PLUS)) {
        const Token op = current().type;
        advance();
        left = makeBinary(std::move(left), op, parseTerm());
    }
    return left;
}

Expr Parser::parseComparison() {
    Expr left = parseAdditive();
    if (match(Token::TT_LESS) || match(Token::TT_GREATER)
        || match(Token::TT_LESS_EQUAL) || match(Token::TT_GREATER_EQUAL)) {
        const Token op = current().type;
        advance();
        left = makeBinary(std::move(left), op, parseAdditive());
        return left;
    }
    return left;
}

Expr Parser::parseEquality() {
    Expr left = parseComparison();
    if (match(Token::TT_DOUBLE_EQUAL) || match(Token::TT_NOT_EQUAL)) {
        const Token op = current().type;
        advance();
        left = makeBinary(std::move(left), op, parseComparison());
        return left;
    }
    return left;
}

Expr Parser::parseExpression() {
    return parseEquality();
}




















