#include "Expr.hpp"
#include <sstream>

Expr::Expr(Token value) 
: _value(TokenToLoxObj(value)), 
_opp(TokenType::NIL, 0, "") 
{ }

Expr::Expr(Token opp, Expr *left, Expr *right)
: _opp(opp)
, _left(left)
, _right(right)
{ }

Expr::~Expr()
{
    if (_left)  { delete _left; }
    if (_right) { delete _right; }
}

void Expr::SetGrouped(bool grouped) {_grouped = grouped;}
bool Expr::GetGrouped() {return _grouped;}

void Expr::SetValue(LoxObj value) {_value = value;};
LoxObj Expr::GetValue() {return _value;};

Token Expr::GetOpp() { return _opp; }
Expr *Expr::GetLeft() { return _left; }
Expr *Expr::GetRight() { return _right; };


std::string Expr::ToString() const {
    std::stringstream ss;
    if (!_left && !_right) { 
        // Literal.
        if (_value.ObjType == LoxType::LOX_NUMBER)   { ss << _value.Number; }
        else if (_value.ObjType == LoxType::LOX_NIL) { ss << "nil"; } 
        else                                         { ss << _value.String; }
    } else if (!_left && _right) { 
        // Uniary.
        ss << "(" << TOKEN_TYPE_TO_STRING[_opp.GetType()] << " " << _right->ToString() << ")";
    } else if (_left && _right) { 
        // Binary. 
        ss << "(" << TOKEN_TYPE_TO_STRING[_opp.GetType()] << " " << _left->ToString() << " " << _right->ToString() << ")";
    } else {
        ss << "(UNKNOWN Expr)";
    }
    return ss.str();
}

std::ostream& operator<<(std::ostream& os, const Expr& expr) {
    os << expr.ToString();
    return os;
}


LoxObj Expr::TokenToLoxObj(Token token) {
    LoxObj object;
    switch (token.GetType()) {
        case TokenType::STRING:
            object.ObjType = LoxType::LOX_STRING;
            object.String = token.GetString();
            break;
        case TokenType::NUMBER:
            object.ObjType = LoxType::LOX_NUMBER;
            object.Number = token.GetNumber();
            break;
        case TokenType::TRUE:
            object.ObjType = LoxType::LOX_BOOL;
            object.Bool = true;
            break;
        case TokenType::FALSE:
            object.ObjType = LoxType::LOX_BOOL;
            object.Bool = false;
            break;
        case TokenType::NIL:
            object.ObjType = LoxType::LOX_NIL;
            break;
        default:
            break;
    }
    return object;
}