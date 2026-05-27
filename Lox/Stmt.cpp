#include "Stmt.hpp"

Stmt::Stmt() : Prefix(Token(TokenType::NIL, 0, "")) 
{ }

Stmt::Stmt(Token token, Expr *expr) : Prefix(token), Expersion(expr) 
{ }

    