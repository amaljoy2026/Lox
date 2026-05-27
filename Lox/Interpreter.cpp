#include "Interpreter.hpp"
#include <stdexcept>
#include <sstream>
#include <iostream>

Interpreter::Interpreter(ErrorReport& error) : _error(error) 
{ }

void Interpreter::Interpret(std::vector<Stmt> statements) {
    try {
        for (Stmt stmt : statements)
            EvaluateStmt(stmt);
    } catch (std::runtime_error& err) {
        _error.Report(err.what());
    }
}

void Interpreter::EvaluateStmt(Stmt stmt) {
    if (stmt.Prefix.GetType() == TokenType::PRINT)
        EvaluatePrintStmt(stmt);
    else
        EvaluateExprStmt(stmt);
}

void Interpreter::EvaluatePrintStmt(Stmt stmt) {
    EvaluateExpr(stmt.Expersion);
    LoxObj value = stmt.Expersion->GetValue();
    std::cout << value << std::endl;
}

void Interpreter::EvaluateExprStmt(Stmt stmt) {
    EvaluateExpr(stmt.Expersion);
}

void Interpreter::EvaluateExpr(Expr *expr) {
    Expr *left = expr->GetLeft();
    Expr *right = expr->GetRight();
    if (expr->GetGrouped())                        EvaluateGroup(expr);
    else if (left == nullptr && right != nullptr)  EvaluateUnary(expr);
    else if (left != nullptr && right != nullptr)  EvaluateBinary(expr);
}

void Interpreter::EvaluateGroup(Expr *expr) {
    expr->SetGrouped(false);
    EvaluateExpr(expr);
    expr->SetGrouped(true);
}

void Interpreter::EvaluateUnary(Expr *expr) {
    EvaluateExpr(expr->GetRight());
    LoxObj obj = expr->GetRight()->GetValue();
    LoxObj rst = LoxObj();
    Token opp = expr->GetOpp();
    switch (opp.GetType()) {
        case TokenType::MINUS:
            CheckNumberOperand(opp, obj);
            rst.ObjType = LoxType::LOX_NUMBER;
            rst.Number = -obj.Number;
            expr->SetValue(rst);
            break;
        case TokenType::BANG:
            rst.ObjType = LoxType::LOX_BOOL;
            rst.Bool = !IsTruthy(obj);
            expr->SetValue(rst);
            break;
        default:
            break;
    }
}

void Interpreter::EvaluateBinary(Expr *expr) {
    EvaluateExpr(expr->GetLeft());
    EvaluateExpr(expr->GetRight());
    LoxObj left = expr->GetLeft()->GetValue();
    LoxObj right = expr->GetRight()->GetValue();
    Token opp = expr->GetOpp();
    LoxObj rst = LoxObj();
    rst.ObjType = LoxType::LOX_NUMBER;
    switch (opp.GetType()) {
        case TokenType::MINUS:
            CheckNumberOperand(opp, left);
            CheckNumberOperand(opp, right);
            rst.Number = left.Number - right.Number;
            expr->SetValue(rst);
            break;
        case TokenType::SLASH:
            CheckNumberOperand(opp, left);
            CheckNumberOperand(opp, right);
            rst.Number = left.Number / right.Number;
            expr->SetValue(rst);
            break;
        case TokenType::STAR:
            CheckNumberOperand(opp, left);
            CheckNumberOperand(opp, right);
            rst.Number = left.Number * right.Number;
            expr->SetValue(rst);
            break;
        case TokenType::PLUS:
            if (left.ObjType == LoxType::LOX_STRING && right.ObjType == LoxType::LOX_STRING) {
                rst.ObjType = LoxType::LOX_STRING;
                rst.String = left.String + right.String;
            } else if (left.ObjType == LoxType::LOX_NUMBER && right.ObjType == LoxType::LOX_NUMBER) {
                rst.Number = left.Number + right.Number;
            } else {
                std::stringstream ss;
                ss << "[line " << opp.GetLine() << "] + operands must be both numbers or both strings";
                throw std::runtime_error(ss.str());
            }
            expr->SetValue(rst);
            break;
        case TokenType::GREATER:
            CheckNumberOperand(opp, left);
            CheckNumberOperand(opp, right);
            rst.ObjType = LoxType::LOX_BOOL;
            rst.Bool = left.Number > right.Number;
            expr->SetValue(rst);
        case TokenType::GREATER_EQUAL:
            CheckNumberOperand(opp, left);
            CheckNumberOperand(opp, right);        
            rst.ObjType = LoxType::LOX_BOOL;
            rst.Bool = left.Number >= right.Number;
            expr->SetValue(rst);
        case TokenType::LESS:
            CheckNumberOperand(opp, left);
            CheckNumberOperand(opp, right);        
            rst.ObjType = LoxType::LOX_BOOL;
            rst.Bool = left.Number < right.Number;
            expr->SetValue(rst);
        case TokenType::LESS_EQUAL:
            CheckNumberOperand(opp, left);
            CheckNumberOperand(opp, right);        
            rst.ObjType = LoxType::LOX_BOOL;
            rst.Bool = left.Number <= right.Number;
            expr->SetValue(rst);            
        case TokenType::BANG_EQUAL:
            rst.ObjType = LoxType::LOX_BOOL;
            rst.Bool = !IsEqual(left, right);
            expr->SetValue(rst);
        case TokenType::EQUAL_EQUAL:
            rst.ObjType = LoxType::LOX_BOOL;
            rst.Bool = IsEqual(left, right);
            expr->SetValue(rst);
        default:
            break;
    }
}

bool Interpreter::IsTruthy(LoxObj obj) {
    if (obj.ObjType == LoxType::LOX_NIL) return false;
    if (obj.ObjType == LoxType::LOX_BOOL) return obj.Bool;
    return true;
}

bool Interpreter::IsEqual(LoxObj a, LoxObj b) {
    if (a.ObjType != b.ObjType) return false;
    switch (a.ObjType) {
        case LoxType::LOX_STRING:
            return a.String == b.String;
        case LoxType::LOX_NUMBER:
            return a.Number == b.Number;
        case LoxType::LOX_BOOL:
            return a.Bool == b.Bool;
        case LoxType::LOX_NIL:
            return true;           
    }
    return false; // unreachable
}

void Interpreter::CheckNumberOperand(Token opp, LoxObj operand) {
    if (operand.ObjType == LoxType::LOX_NUMBER) return;
    std::stringstream ss;
    ss << "[line " << opp.GetLine() << "] operand " << operand 
        << " for opperator " << opp.GetLexeme() << " operand must be a number";
    throw std::runtime_error(ss.str());
}