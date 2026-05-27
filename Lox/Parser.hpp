#ifndef PARSER_HPP
#define PARSER_HPP

#include <vector>
#include "Token.hpp"
#include "ErrorReport.hpp"
#include "Expr.hpp"
#include "Stmt.hpp"

class Parser
{
public:
    Parser(std::vector<Token> tokens, ErrorReport& error);
    std::vector<Stmt> Parse();
private:
    Stmt Statement();
    Stmt PrintStmt();
    Stmt ExprStmt();
    Expr *Expression();
    Expr *Equality();
    Expr *Comparison();
    Expr *Term();
    Expr *Factor();
    Expr *Unary();
    Expr *Primary();
    bool Match(std::vector<TokenType> types);
    bool Check(TokenType type);
    Token Advance();
    Token Previous();
    Token Peek();
    bool IsAtEnd();
    Token Expect(TokenType type, std::string message);
    void Error(Token token, std::string message);
    void Synchronize();
    
    std::vector<Token> _tokens;
    size_t _current = 0;
    ErrorReport& _error;
};

#endif // PARSER_HPP
