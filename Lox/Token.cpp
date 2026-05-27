#include <sstream>
#include "Token.hpp"

const char *TOKEN_TYPE_TO_STRING[39] = {
    // Single-character tokens.
    "LEFT_PAREN", "RIGHT_PAREN", "LEFT_BRACE", "RIGHT_BRACE",
    "COMMA", "DOT", "MINUS", "PLUS", "SEMICOLON", "SLASH", "STAR",

    // One or two character tokens.
    "BANG", "BANG_EQUAL",
    "EQUAL", "EQUAL_EQUAL",
    "GREATER", "GREATER_EQUAL",
    "LESS", "LESS_EQUAL",

    // Literals.
    "IDENTIFIER", "STRING", "NUMBER",

    // Keywords.
    "AND", "CLASS", "ELSE", "FALSE", "FUN", "FOR", "IF", "NIL", "OR",
    "PRINT", "RETURN", "SUPER", "THIS", "TRUE", "VAR", "WHILE",

    // End of Input
    "EOI"
};

Token::Token(TokenType type, size_t line, std::string lexeme) {
    _type = type;
    _line = line;
    _lexeme = lexeme;
}

void Token::SetString(std::string& text) { _string = text; }
void Token::SetNumber(double value)      { _number = value; }

TokenType   Token::GetType()   const  { return _type; }
size_t      Token::GetLine()   const  { return _line; }
std::string Token::GetLexeme() const  { return _lexeme; }
std::string Token::GetString() const  { return _string; }
double      Token::GetNumber() const  { return _number; }

std::string Token::ToString() const {
    std::stringstream ss;
    ss << "< " << _line << ", " << TOKEN_TYPE_TO_STRING[_type] << ", " << _lexeme << " >";
    return ss.str();
}

std::ostream& operator<<(std::ostream& os, const Token& token) {
    os << token.ToString();
    return os;
}