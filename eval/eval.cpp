//
// Created by percy on 01-01-2027.
//

#include "eval.h"

#include <iostream>
#include <stdexcept>

template <typename T>
static Value applyOp(const Token op, const T a, const T b) {
    if ((op == Token::TT_SLASH || op == Token::TT_MOD) && b == 0) {
        throw std::runtime_error("cant divide by 0");
    }

    switch (op) {
        case Token::TT_PLUS:  return Value{a + b};
        case Token::TT_MINUS: return Value{a - b};
        case Token::TT_STAR:  return Value{a * b};
        case Token::TT_SLASH: return Value{a / b};
        case Token::TT_MOD:
            if constexpr (std::is_same_v<T, int>) {
                return Value{a % b};
            } else {
                throw std::runtime_error("'%' needs whole numbers");
            }
        case Token::TT_LESS:          return Value{a < b};
        case Token::TT_GREATER:       return Value{a > b};
        case Token::TT_LESS_EQUAL:    return Value{a <= b};
        case Token::TT_GREATER_EQUAL: return Value{a >= b};
        case Token::TT_DOUBLE_EQUAL:  return Value{a == b};
        case Token::TT_NOT_EQUAL:     return Value{a != b};
        default: throw std::runtime_error("unknown operator");
    }
}

static double toDouble(const Value& value) {
    if (const int* n = std::get_if<int>(&value.val)) return *n;
    if (const double* n = std::get_if<double>(&value.val)) return *n;
    throw std::runtime_error("expected a number");
}

static Value applyUnary(const Token op, const Value& value) {
    if (op == Token::TT_NOT) {
        if (const bool* b = std::get_if<bool>(&value.val)) return Value{!*b};
        throw std::runtime_error("'!' needs a true or false value");
    }

    if (op == Token::TT_MINUS) {
        if (const int* n = std::get_if<int>(&value.val)) return Value{-*n};
        return Value{-toDouble(value)};
    }

    throw std::runtime_error("unknown operator");
}

void exec(const Stmt& s, Env& env) {
    std::visit([&env]<typename T0>(const T0& s) {
        using T = std::decay_t<T0>;
        if constexpr (std::is_same_v<T, LetStmt>) {
            Value v = eval(s.expr, env);
            env[s.name] = v;
        }
        else if constexpr  (std::is_same_v<T, AssignStmt>) {
            Value v = eval(s.expr, env);
            if (env.contains(s.name)) {
                env[s.name] = v;
            }else {
                throw std::runtime_error("'" + s.name + "' does not exist");
            }
        }
        else if constexpr (std::is_same_v<T, ExprStmt>) {
            std::cout << "=> ";
            print_value(eval(s.expr, env));
            std::cout << std::endl;
        }
        else {
            throw std::runtime_error("cant run this statement pepesadge");
        }
    }, s.node);
}

Value eval(const Expr& expr, Env& env) {
    return std::visit([&env]<typename t0>(t0& e) -> Value {
        using T = std::decay_t<decltype(e)>;
        if constexpr (std::is_same_v<T, NumericLiteral>) {
            return std::visit([](const auto& n) { return Value{n}; }, e.value);
        }
        else if constexpr (std::is_same_v<T, StringLiteral>) {
            return Value{e.value};
        }
        else if constexpr (std::is_same_v<T, UnaryExpr>) {
            return applyUnary(e.op, eval(*e.left, env));
        }
        else if constexpr (std::is_same_v<T, BinaryExpr>) {
            const Value left = eval(*e.left, env);
            const Value right = eval(*e.right, env);

            const int* a = std::get_if<int>(&left.val);
            const int* b = std::get_if<int>(&right.val);
            if (a && b) return applyOp(e.op, *a, *b);

            return applyOp(e.op, toDouble(left), toDouble(right));
        }
        else if constexpr (std::is_same_v<T, VariableExpr>) {
            if (env.contains(e.name)) {
                return env[e.name];
            }
            throw std::runtime_error("cant evaluate variable '" + e.name + "' yet");
        }
        else {
            throw std::runtime_error("cant evaluate this expression yet");
        }
    }, expr.node);
}

void print_value(const Value& value) {
    std::visit([]<typename t0>(t0& v) {
        using T = std::decay_t<decltype(v)>;
        if constexpr (std::is_same_v<T, std::monostate>) {
            std::cout << "()";
        }
        else if constexpr (std::is_same_v<T, bool>) {
            std::cout << (v ? "true" : "false");
        }
        else {
            std::cout << v;
        }
    }, value.val);
}
