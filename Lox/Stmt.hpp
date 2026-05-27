#ifndef STMT_HPP
#define STMT_HPP

#include "Token.hpp"
#include "Expr.hpp"

struct Stmt
{
    Stmt();
    Stmt(Token token, Expr *expr);
    Token Prefix;
    Expr *Expersion = nullptr;
};

#endif // STMT_HPP
