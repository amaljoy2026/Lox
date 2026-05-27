#ifndef INTERPRETER_HPP
#define INTERPRETER_HPP

#include <vector>
#include "LoxObj.hpp"
#include "ErrorReport.hpp"
#include "Stmt.hpp"

class Interpreter
{
public:
    Interpreter(ErrorReport& error);
    void Interpret(std::vector<Stmt> statements);
private:
    void EvaluateStmt(Stmt stmt);
    void EvaluatePrintStmt(Stmt stmt);
    void EvaluateExprStmt(Stmt stmt);
    void EvaluateExpr(Expr *expr);
    void EvaluateGroup(Expr *expr);
    void EvaluateUnary(Expr *expr);
    void EvaluateBinary(Expr *expr);
    bool IsTruthy(LoxObj obj);
    bool IsEqual(LoxObj a, LoxObj b);
    void CheckNumberOperand(Token opp, LoxObj operand);
    
    ErrorReport& _error;
};

#endif // INTERPRETER_HPP
