#include "Scanner.hpp"
#include <sstream>

std::unordered_map<std::string, TokenType> KEYWORDS = {
   {"and",    AND},
   {"class",  CLASS},
   {"else",   ELSE},
   {"false",  FALSE},
   {"for",    FOR},
   {"fun",    FUN},
   {"if",     IF},
   {"nil",    NIL},
   {"or",     OR},
   {"print",  PRINT},
   {"return", RETURN},
   {"super",  SUPER},
   {"this",   THIS},
   {"true",   TRUE},
   {"var",    VAR},
   {"while",  WHILE}
};

Scanner::Scanner(std::string& source, ErrorReport& error) 
: _error(error)
, _source(source)
{ }

std::vector<Token> Scanner::ScanTokens() {
    while ( !IsAtEnd() ) {
        _start = _current;
        ScanToken();
    }
    _tokens.push_back({TokenType::EOI, _line, ""});
    return _tokens;
}

bool Scanner::IsAtEnd() {
    return _current >= _source.size();
}

char Scanner::Advance() {
    return _source[_current++];
}

bool Scanner::Match(char c) {
    if (IsAtEnd()) return false;
    if (_source[_current] != c) return false;
    _current++;
    return true;
}

char Scanner::Peek() {
    return IsAtEnd() ? '\0' : _source[_current];
}

char Scanner::PeekNext() {
    return _current + 1 >= _source.size() ? '\0' : _source[_current+1]; 
}

void Scanner::AddToken(TokenType type) {
    AddToken(type, "");
}

void Scanner::AddToken(TokenType type, std::string string_literal) {
    std::string text = _source.substr(_start, _current - _start);
    Token token {type, _line, text};
    token.SetString(string_literal);
    _tokens.push_back(token);
}

void Scanner::AddToken(TokenType type, double value) {
    std::string text = _source.substr(_start, _current - _start);
    Token token {type, _line, text};
    token.SetNumber(value);
    _tokens.push_back(token);
}

void Scanner::String() {
    while (Peek() != '"' && !IsAtEnd()) {
        if (Peek() == '\n') _line++;
        Advance();
    }
    if (IsAtEnd()) {
        _error.Report(_line, "", "unterminated string");
        return;
    }
    Advance();
    std::string literal = _source.substr(_start + 1, _current - _start - 2);
    AddToken(TokenType::STRING, literal);
}

bool Scanner::IsDigit(char c) {
    return c >= '0' and c <= '9';
}

void Scanner::Number() {
    while (IsDigit(Peek())) Advance();
    if (Peek() == '.' && IsDigit(PeekNext())) {
        Advance();
        while (IsDigit(Peek())) Advance();
    }
    std::string literal = _source.substr(_start, _current - _start);
    std::stringstream ss(literal);
    double value;
    ss >> value;
    AddToken(TokenType::NUMBER, value);
}

bool Scanner::IsAlpha(char c) {
    return (c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z') || c == '_'; 
}

bool Scanner::IsAlphaNumeric(char c) {
    return IsAlpha(c) || IsDigit(c);
}

void Scanner::Identifier() {
    while (IsAlphaNumeric(Peek())) Advance();
    std::string identifier = _source.substr(_start, _current - _start);
    if (KEYWORDS.count(identifier) > 0)
        AddToken(KEYWORDS[identifier]);
    else
        AddToken(TokenType::IDENTIFIER);
}

void Scanner::ScanToken() {
    char c = Advance();
    switch (c) {
        case '(': AddToken(TokenType::LEFT_PAREN);  break;
        case ')': AddToken(TokenType::RIGHT_PAREN); break;
        case '{': AddToken(TokenType::LEFT_BRACE);  break;
        case '}': AddToken(TokenType::RIGHT_BRACE); break;
        case ',': AddToken(TokenType::COMMA);       break;
        case '.': AddToken(TokenType::DOT);         break;
        case '-': AddToken(TokenType::MINUS);       break;
        case '+': AddToken(TokenType::PLUS);        break;
        case ';': AddToken(TokenType::SEMICOLON);   break;
        case '*': AddToken(TokenType::STAR);        break;
        case '!':
            AddToken(Match('=') ? TokenType::BANG_EQUAL : TokenType::BANG);
            break;
        case '=':
            AddToken(Match('=') ? TokenType::EQUAL_EQUAL : TokenType::EQUAL);
            break;
        case '<':
            AddToken(Match('=') ? TokenType::LESS_EQUAL : TokenType::LESS);
            break;
        case '>':
            AddToken(Match('=') ? TokenType::GREATER_EQUAL : TokenType::GREATER);
            break;
        case '/':
            if (Match('/')) while(Peek() != '\n' && !IsAtEnd()) Advance();
            else AddToken(TokenType::SLASH);
        case ' ':
        case '\r':
        case '\t':
            // Ignore whitespace.
            break;
        case '\n':
            _line++;
            break;
        case '"':
            String();
            break;
        default:
            if (IsDigit(c)) Number();
            else if (IsAlpha(c)) Identifier();
            else _error.Report(_line, "", "unexpected character");
            break;
    }
}