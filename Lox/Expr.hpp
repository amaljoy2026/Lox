#ifndef EXPR_HPP
#define EXPR_HPP

#include "Token.hpp"
#include "LoxObj.hpp"

class Expr
{
public:
    Expr(Token value);
    Expr(Token opp, Expr *left, Expr *right);
    ~Expr();
    void SetGrouped(bool grouped);
    bool GetGrouped();
    void SetValue(LoxObj value);
    LoxObj GetValue();
    std::string ToString() const;
    Expr *GetLeft();
    Expr *GetRight();
    Token GetOpp();
    friend std::ostream& operator<<(std::ostream& os, const Expr& expr);
private:
    LoxObj TokenToLoxObj(Token token);
    bool _grouped = false;
    LoxObj _value;
    Token _opp;
    Expr *_left = nullptr;
    Expr *_right = nullptr;
};

#endif // EXPR_HPP
