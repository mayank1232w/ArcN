//
// Created by percy on 25-12-2026.
//

#ifndef ARCN_AST_H
#define ARCN_AST_H

#include <iostream>
#include <memory>
#include <string>
#include <type_traits>
#include <variant>
#include <vector>

#include "../lexer/token.h"

struct Expr;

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

struct Expr {
    std::variant<NumericLiteral,
                VariableExpr,
                BinaryExpr,
                CallExpr,
                UnaryExpr,
                StringLiteral> node;
};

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
    }, expr.node);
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
