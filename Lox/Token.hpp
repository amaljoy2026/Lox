#ifndef TOKEN_HPP
#define TOKEN_HPP

#include <string>

enum TokenType {
    // Single-character tokens.
    LEFT_PAREN, RIGHT_PAREN, LEFT_BRACE, RIGHT_BRACE,
    COMMA, DOT, MINUS, PLUS, SEMICOLON, SLASH, STAR,

    // One or two character tokens.
    BANG, BANG_EQUAL,
    EQUAL, EQUAL_EQUAL,
    GREATER, GREATER_EQUAL,
    LESS, LESS_EQUAL,

    // Literals.
    IDENTIFIER, STRING, NUMBER,

    // Keywords.
    AND, CLASS, ELSE, FALSE, FUN, FOR, IF, NIL, OR,
    PRINT, RETURN, SUPER, THIS, TRUE, VAR, WHILE,

    // End of Input
    EOI
};

extern const char *TOKEN_TYPE_TO_STRING[39];

class Token {
public:
    Token(TokenType type, size_t line, std::string lexeme);
    void SetString(std::string& text);
    void SetNumber(double value);
    TokenType GetType() const;
    size_t GetLine() const;
    std::string GetLexeme() const;
    std::string GetString() const;
    double GetNumber() const;
    std::string ToString() const;
    friend std::ostream& operator<<(std::ostream& os, const Token& token);
private:
    TokenType   _type;
    size_t      _line;
    std::string _lexeme;
    std::string _string;
    double      _number;
};

#endif