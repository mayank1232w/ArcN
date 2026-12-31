//
// Created by percy on 20-12-2026.
//

#ifndef ARCN_PARSER_H
#define ARCN_PARSER_H

#include "../lexer/lexer.h"
#include "../ast/ast.h"

struct Parser {
    explicit Parser(std::vector<TokenType> tokens);
    uint32_t index;
    std::vector<TokenType> tokens;

    [[nodiscard]] const TokenType& current() const;
    [[nodiscard]] const TokenType& peek() const;
    [[nodiscard]] bool match(Token t) const;
    void advance();
    void expect(Token type, const std::string& what);

    Expr parsePrimary();
    Expr parseTerm();
    Expr parseAdditive();
    Expr parseUnary();

    Expr parseComparison();
    Expr parseEquality();

    Expr parseExpression();

    Stmt parseLet();

    Stmt parseStatement();

    std::vector<Stmt> parseProgram();

    Stmt parseAssignment();

    [[nodiscard]] bool startsStatement() const;

    [[nodiscard]] bool isAssignment() const;

    Expr parseBlock();

    std::vector<Param> parseParam();

    Stmt parseFunction();

    Expr parseIfExpression();

    Stmt parseWhile();

    Stmt parseReturn();
};


#endif //ARCN_PARSER_H
