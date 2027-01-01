//
// Created by percy on 01-01-2027.
//

#ifndef ARCN_EVAL_H
#define ARCN_EVAL_H

#include <variant>
#include <string>
#include "../ast/ast.h"
#include <unordered_map>

struct Value {
    std::variant<std::monostate, int, double, bool, std::string> val;
};

using Env = std::unordered_map<std::string, Value>;

void exec(const Stmt& s, Env& env);
Value eval(const Expr& expr, Env& env);
void print_value(const Value& value);

#endif //ARCN_EVAL_H
