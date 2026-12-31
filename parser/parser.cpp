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

    if (match(Token::TT_IF)) {
        return parseIfExpression();
    }

    // Parenthesized expression are parsed here
    if (match(Token::TT_LPAREN)) {
        advance();
        Expr expr = parseExpression();
        expect(Token::TT_RPAREN, "')'");
        return expr;
    }

    if (match(Token::TT_LBRACE)) {
        return parseBlock();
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

Stmt Parser::parseLet() {
    expect(Token::TT_LET, "'let'");

    const std::string name = current().value;
    expect(Token::TT_IDENTIFIER, "a name after 'let'");

    std::optional<std::string> type;
    if (match(Token::TT_COLON)) {
        advance();
        type = current().value;
        expect(Token::TT_IDENTIFIER, "a type after ':'");
    }

    expect(Token::TT_EQUAL, "'='");
    Expr expr = parseExpression();
    expect(Token::TT_SEMICOLON, "';'");

    return Stmt{LetStmt{name, type, std::move(expr)}};
}


static std::optional<Token> compoundOp(const Token t) {
    switch (t) {
        case Token::TT_PLUS_EQUAL:  return Token::TT_PLUS;
        case Token::TT_MINUS_EQUAL: return Token::TT_MINUS;
        case Token::TT_STAR_EQUAL:  return Token::TT_STAR;
        case Token::TT_SLASH_EQUAL: return Token::TT_SLASH;
        case Token::TT_MOD_EQUAL:   return Token::TT_MOD;
        default:                    return std::nullopt;
    }
}

bool Parser::isAssignment() const {
    return match(Token::TT_IDENTIFIER)
        && (peek().type == Token::TT_EQUAL || compoundOp(peek().type));
}

// An if or a block already ends in '}', so the ';' after it is optional
static bool endsWithBlock(const Expr& expr) {
    return std::holds_alternative<IfExpr>(expr.node)
        || std::holds_alternative<BlockExpr>(expr.node);
}

Stmt Parser::parseStatement() {
    if (match(Token::TT_LET)) {
        Stmt letStmt = parseLet();
        return letStmt;
    }

    if (match(Token::TT_IDENTIFIER) && isAssignment()) {
        return parseAssignment();
    }

    if (match(Token::TT_IDENTIFIER) && peek().type == Token::TT_DOUBLE_COLON) {
        return parseFunction();
    }

    if (match(Token::TT_WHILE)) return parseWhile();
    if (match(Token::TT_RETURN)) return parseReturn();

    if (match(Token::TT_BREAK)) {
        advance();
        expect(Token::TT_SEMICOLON, "';'");
        return Stmt{BreakStmt{}};
    }

    if (match(Token::TT_CONTINUE)) {
        advance();
        expect(Token::TT_SEMICOLON, "';'");
        return Stmt{ContinueStmt{}};
    }

    Expr expr = parseExpression();
    if (match(Token::TT_SEMICOLON)) {
        advance();
    } else if (!endsWithBlock(expr)) {
        throw std::runtime_error("Expected ';'");
    }
    return Stmt{ExprStmt{std::move(expr)}};
}

std::vector<Stmt> Parser::parseProgram() {
    std::vector<Stmt> program;
    while (!match(Token::TT_EOF)) {
        program.push_back(parseStatement());
    }
    return program;
}

Stmt Parser::parseAssignment() {
    const std::string name = current().value;
    expect(Token::TT_IDENTIFIER, "a name");

    const std::optional<Token> op = compoundOp(current().type);
    if (op) {
        advance();
    } else {
        expect(Token::TT_EQUAL, "'='");
    }

    Expr expr = parseExpression();
    expect(Token::TT_SEMICOLON, "';'");

    if (op) {
        expr = makeBinary(Expr{VariableExpr{name}}, *op, std::move(expr));
    }

    return Stmt{AssignStmt{name, std::move(expr)}};
}

bool Parser::startsStatement() const {
    return match(Token::TT_LET) || match(Token::TT_WHILE) || match(Token::TT_BREAK)
            || match(Token::TT_CONTINUE) || match(Token::TT_RETURN) ||isAssignment();
}

Expr Parser::parseBlock() {
    expect(Token::TT_LBRACE, "'{'");
    std::vector<Stmt> block;
    std::unique_ptr<Expr> result;

    while (!match(Token::TT_RBRACE) && !match(Token::TT_EOF)) {
        if (startsStatement()) {
            block.push_back(parseStatement());
            continue;
        }

        Expr expr = parseExpression();
        if (match(Token::TT_SEMICOLON)) {
            advance();
            block.push_back(Stmt{ExprStmt{std::move(expr)}});
        } else if (endsWithBlock(expr) && !match(Token::TT_RBRACE)) {
            block.push_back(Stmt{ExprStmt{std::move(expr)}});
        } else {
            result = std::make_unique<Expr>(std::move(expr));
            break;
        }
    }

    expect(Token::TT_RBRACE, "'}'");
    return Expr{BlockExpr{std::move(block), std::move(result)}};
}

std::vector<Param> Parser::parseParam() {
    std::vector<Param> param;
    if (match(Token::TT_RPAREN)) {
        return param;
    }

    while (true) {
        const std::string name = current().value;

        expect(Token::TT_IDENTIFIER, "a name");
        expect(Token::TT_COLON, "':'");

        const std::string type = current().value;
        expect(Token::TT_IDENTIFIER, "a type after ':'");

        param.push_back({name, type});

        if (!match(Token::TT_COMMA)) {
            break;
        }
        advance();
    }
    return param;
}

Stmt Parser::parseFunction() {
    const std::string name = current().value;

    expect(Token::TT_IDENTIFIER, "a function name");
    expect(Token::TT_DOUBLE_COLON, "'::'");

    expect(Token::TT_LPAREN, "'('");
    std::vector<Param> params = parseParam();
    expect(Token::TT_RPAREN, "')'");

    std::optional<std::string> type = std::nullopt;

    if (match(Token::TT_ARROW)) {
        advance();
        type = current().value;
        expect(Token::TT_IDENTIFIER, "a return type after '->'");
    }
    Expr expr = parseBlock();
    return Stmt{FunctionStmt{name, std::move(params), type, std::move(expr)}};
}

Expr Parser::parseIfExpression() {
    expect(Token::TT_IF, "if keyword");
    Expr condition = parseExpression();
    Expr ifBody = parseBlock();
    if (!match(Token::TT_ELSE)) {
        return Expr{IfExpr{std::make_unique<Expr>(std::move(condition)), std::make_unique<Expr>(std::move(ifBody))}};
    }
    expect(Token::TT_ELSE, "else");
    Expr elseBody = match(Token::TT_IF) ? parseIfExpression() : parseBlock();
    return Expr{IfExpr{std::make_unique<Expr>(std::move(condition)),
        std::make_unique<Expr>(std::move(ifBody)), std::make_unique<Expr>(std::move(elseBody))}};
}

Stmt Parser::parseWhile() {
    expect(Token::TT_WHILE, "while keyword");
    Expr condition = parseExpression();
    Expr body = parseBlock();

    return Stmt{WhileStmt{std::move(condition), std::move(body)}};
}

Stmt Parser::parseReturn() {
    expect(Token::TT_RETURN, "return value");
    if (match(Token::TT_SEMICOLON)) {
        advance();
        return Stmt{ReturnStmt{}};
    }
    Expr expr = parseExpression();
    expect(Token::TT_SEMICOLON, "';'");
    return Stmt{ReturnStmt{std::move(expr)}};
}



