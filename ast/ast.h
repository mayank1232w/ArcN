//
// Created by percy on 25-12-2026.
//

#ifndef ARCN_AST_H
#define ARCN_AST_H

#include <memory>
#include <string>
#include <variant>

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

struct Expr {
    std::variant<NumericLiteral, VariableExpr, BinaryExpr> node;
};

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
