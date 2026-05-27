#ifndef SCANNER_HPP
#define SCANNER_HPP

#include <string>
#include <vector>
#include <unordered_map>
#include "Token.hpp"
#include "ErrorReport.hpp"

extern std::unordered_map<std::string, TokenType> KEYWORDS;

class Scanner
{
public:
    Scanner(std::string& source, ErrorReport& error);
    std::vector<Token> ScanTokens();
private:
    bool IsAtEnd();
    void ScanToken();
    char Advance();
    bool Match(char c);
    char Peek();
    char PeekNext();
    void AddToken(TokenType type);
    void AddToken(TokenType type, std::string literal);
    void AddToken(TokenType type, double value);
    void String();
    bool IsDigit(char c);
    void Number();
    bool IsAlpha(char c);
    bool IsAlphaNumeric(char c);
    void Identifier();
    
    
    ErrorReport& _error;
    std::string _source;
    std::vector<Token> _tokens;
    size_t _start = 0;
    size_t _current = 0;
    size_t _line = 1;
};

#endif // SCANNER_HPP
