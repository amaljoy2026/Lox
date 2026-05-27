#include "Parser.hpp"
#include <stdexcept>

Parser::Parser(std::vector<Token> tokens, ErrorReport& error)
: _tokens(tokens), _error(error)
{}

std::vector<Stmt> Parser::Parse(){
    std::vector<Stmt> statements;
    while (!IsAtEnd()) {
        statements.push_back(Statement());
    }
    return statements;
}

Stmt Parser::Statement() {
    if (Match({TokenType::PRINT})) return PrintStmt();
    return ExprStmt();
}

Stmt Parser::PrintStmt() {
    Stmt stmt;
    stmt.Prefix = Previous();
    Expr *expr = Expression();
    stmt.Expersion = expr;
    Expect(TokenType::SEMICOLON, "expect ';' after expresion");
    return stmt;
}

Stmt Parser::ExprStmt() {
    Expr *expr = Expression();
    Expect(TokenType::SEMICOLON, "expect ';' after expresion");
    return {Token(TokenType::NIL, 0, ""), expr};
}

Expr *Parser::Expression() {
    return Equality();
}

Expr *Parser::Equality() {
    Expr* left = Comparison();
    while (Match({TokenType::BANG_EQUAL, TokenType::EQUAL_EQUAL})) {
        Token opp = Previous();
        Expr *right = Comparison();
        left = new Expr(opp, left, right);
    }
    return left;
}

Expr *Parser::Comparison() {
    Expr *left = Term();
    while (Match({TokenType::GREATER, TokenType::GREATER_EQUAL, TokenType::LESS, TokenType::LESS_EQUAL})) {
        Token opp = Previous();
        Expr *right = Term();
        left = new Expr(opp, left, right);
    }
    return left;
}

Expr *Parser::Term() {
    Expr *left = Factor();
    while (Match({TokenType::MINUS, TokenType::PLUS})) {
        Token opp = Previous();
        Expr *right = Factor();
        left = new Expr(opp, left, right);
    }
    return left;
}

Expr *Parser::Factor() {
    Expr *left = Unary();
    while (Match({TokenType::SLASH, TokenType::STAR})) {
        Token opp = Previous();
        Expr *right = Unary();
        left = new Expr(opp, left, right);
    }
    return left;
}

Expr *Parser::Unary() {
    while (Match({TokenType::BANG, TokenType::MINUS})) {
        Token opp = Previous();
        Expr *right = Unary();
        return new Expr(opp, nullptr, right);
    }
    return Primary();
}

Expr *Parser::Primary() {
    if (Match({TokenType::FALSE, TokenType::TRUE, TokenType::NIL, TokenType::STRING, TokenType::NUMBER})) { 
        return new Expr(Previous());
    }
    
    if (Match({LEFT_PAREN})) {
        Expr *expr = Expression();
        expr->SetGrouped(true);
        Expect(TokenType::RIGHT_PAREN, "expected ')' after expression");
        return expr;
    }
    
    Expect(TokenType::EOI, "expected a bool, nil, string, number or group");
    return new Expr(Peek());
}

bool Parser::Match(std::vector<TokenType> types) {
    for (TokenType type : types) {
        if (Check(type)) { Advance(); return true; }
    }
    return false;
}

bool Parser::Check(TokenType type) {
    if (IsAtEnd()) return false;
    return Peek().GetType() == type;
}

Token Parser::Advance() {
    if (!IsAtEnd()) _current++;
    return Previous();
}

Token Parser::Previous() {
    return _tokens[_current - 1];
}

Token Parser::Peek() {
    return _tokens[_current];
}

bool Parser::IsAtEnd() {
    return Peek().GetType() == TokenType::EOI;
}

Token Parser::Expect(TokenType type, std::string message) {
    if (Check(type)) return Advance();
    Error(Peek(), message);
    return Peek(); // unreachable 
}

void Parser::Error(Token token, std::string message) {
    if (token.GetType() == TokenType::EOI) 
        _error.Report(token.GetLine(), "at end", message);
    else
        _error.Report(token.GetLine(), "at \"" + token.GetLexeme() + "\"", message);
    throw std::runtime_error("");
}

void Parser::Synchronize() {
    Advance();

    while (!IsAtEnd()) {
        if (Previous().GetType() == SEMICOLON) return;

        switch (Peek().GetType()) {
            case TokenType::CLASS:
            case TokenType::FUN:
            case TokenType::VAR:
            case TokenType::FOR:
            case TokenType::IF:
            case TokenType::WHILE:
            case TokenType::PRINT:
            case TokenType::RETURN:
                return;
            default:
                break;
        }

        Advance();
    }
}