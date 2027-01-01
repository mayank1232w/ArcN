//
// Created by percy on 25-12-2026.
//

#ifndef ARCN_AST_H
#define ARCN_AST_H

#include <iostream>
#include <memory>
#include <optional>
#include <string>
#include <type_traits>
#include <variant>
#include <vector>

#include "../lexer/token.h"

struct Expr;
struct Stmt;

struct NumericLiteral {
    std::variant<int, double> value;
};

struct VariableExpr {
    std::string name;
};

struct BinaryExpr {
    std::unique_ptr<Expr> left;
    std::unique_ptr<Expr> right;
    Token op;
};

struct CallExpr {
    std::string callee;
    std::vector<Expr> args;
};

struct UnaryExpr {
    Token op;
    std::unique_ptr<Expr> left;
};

struct StringLiteral {
    std::string value;
};

struct BlockExpr {
    std::vector<Stmt> stmts;
    std::optional<std::unique_ptr<Expr>> expr;
};

struct IfExpr {
    std::unique_ptr<Expr> condition;
    std::unique_ptr<Expr> thenBranch;
    std::unique_ptr<Expr> elseBranch;
};

struct Expr {
    std::variant<NumericLiteral,
                VariableExpr,
                BinaryExpr,
                CallExpr,
                UnaryExpr,
                StringLiteral,
                BlockExpr,
                IfExpr> node;
};

struct LetStmt {
    std::string name;
    std::optional<std::string> type = std::nullopt;
    Expr expr;
};

struct ExprStmt {
    Expr expr;
};

struct AssignStmt {
    std::string name;
    Expr expr;
};

struct Param {
    std::string name;
    std::string type;
};

struct FunctionStmt {
    std::string name;
    std::vector<Param> params;
    std::optional<std::string> type = std::nullopt;
    Expr expr;
};

struct WhileStmt {
    Expr condition;
    Expr body;
};

struct BreakStmt {};
struct ContinueStmt {};

struct ReturnStmt {
    std::optional<Expr> value;
};

struct Stmt {
    std::variant<LetStmt,
                AssignStmt,
                ExprStmt,
                FunctionStmt,
                WhileStmt,
                BreakStmt,
                ContinueStmt,
                ReturnStmt> node;
};

inline void print_stmt(const Stmt& stmt, int depth = 0);

inline void print_parser(const Expr& expr, const int depth = 0) {
    std::cout << std::string(depth * 2, ' ');

    std::visit([depth]<typename T0>(const T0& arg) {
        using T = std::decay_t<T0>;
        if constexpr (std::is_same_v<T, NumericLiteral>) {
            std::visit([](const auto& value) {
                std::cout << "Number " << value << '\n';
            }, arg.value);
        }
        else if constexpr (std::is_same_v<T, VariableExpr>) {
            std::cout << "Variable " << arg.name << '\n';
        }
        else if constexpr (std::is_same_v<T, BinaryExpr>) {
            std::cout << "Binary " << token_name(arg.op) << '\n';
            print_parser(*arg.left, depth + 1);
            print_parser(*arg.right, depth + 1);
        }
        else if constexpr (std::is_same_v<T, CallExpr>) {
            std::cout << "Call " << arg.callee << '\n';
            for (const auto& a : arg.args) {
                print_parser(a, depth + 1);
            }
        }
        else if constexpr (std::is_same_v<T, UnaryExpr>) {
            std::cout << "Unary " << token_name(arg.op) << '\n';
            print_parser(*arg.left, depth + 1);
        }
        else if constexpr (std::is_same_v<T, StringLiteral>) {
            std::cout << "String \"" << arg.value << "\"\n";
        }
        else if constexpr (std::is_same_v<T, BlockExpr>) {
            std::cout << "Block\n";
            for (const Stmt& s : arg.stmts) {
                print_stmt(s, depth + 1);
            }
            if (arg.expr && *arg.expr) {
                std::cout << std::string((depth + 1) * 2, ' ') << "Result\n";
                print_parser(**arg.expr, depth + 2);
            }
        }
        else if constexpr (std::is_same_v<T, IfExpr>) {
           std::cout << "If\n";
            print_parser(*arg.condition, depth + 1);
            print_parser(*arg.thenBranch, depth + 1);
            if (arg.elseBranch) {
                std::cout << std::string(depth * 2, ' ') << "Else\n";
                print_parser(*arg.elseBranch, depth + 1);
            }
        }
    }, expr.node);
}

inline void print_stmt(const Stmt& stmt, const int depth) {
    std::visit([depth]<typename T>(const T& s) {
        const std::string pad(depth * 2, ' ');
        if constexpr (std::is_same_v<T, LetStmt>) {
            std::cout << pad << "Let " << s.name;
            if (s.type) std::cout << " : " << *s.type;
            std::cout << '\n';
        }
        else if constexpr (std::is_same_v<T, ExprStmt>) {
            std::cout << pad << "Expression\n";
        }
        else if constexpr (std::is_same_v<T, AssignStmt>) {
            std::cout << pad << "Assign " << s.name << '\n';
        }
        else if constexpr (std::is_same_v<T, FunctionStmt>) {
            std::cout << pad << "Function " << s.name;
            if (s.type) std::cout << " -> " << *s.type;
            std::cout << '\n';
            for (const Param& param : s.params) {
                std::cout << pad << "Param " << param.name << ":"  << param.type << '\n';
            }
        }
        else if constexpr (std::is_same_v<T, WhileStmt>) {
            std::cout << pad << "While "<< '\n';
            print_parser(s.condition, depth + 1);
            print_parser(s.body, depth + 1);
        }
        else if constexpr (std::is_same_v<T, ContinueStmt>) {
            std::cout << pad << "Continue " << '\n';
        }
        else if constexpr (std::is_same_v<T, ReturnStmt>) {
            std::cout << pad << "Return " << '\n';
            if (s.value) print_parser(*s.value, depth + 1);
        }

        else if constexpr (std::is_same_v<T, BreakStmt>) {
            std::cout << pad << "Break " << '\n';
        }

        if constexpr (requires {s.expr; }) {
            print_parser(s.expr, depth + 1);
        }
    }, stmt.node);
}


int lookup(std::string name);

//
// inline int eval(const Expr& expr) {
//     return std::visit([]<typename T0>(const T0& arg) {
//         using T = std::decay_t<T0>;
//         if constexpr  (std::is_same_v<T, NumericLiteral>) {
//             return std::get<int>(arg.value);
//             // TODO: add the return for the double too
//         }else if constexpr (std::is_same_v<T, VariableExpr>) {
//             return lookup(arg.name);
//         }else if constexpr (std::is_same_v<T, BinaryExpr>) {
//
//         }
//     }, expr.node);
// }


#endif //ARCN_AST_H
