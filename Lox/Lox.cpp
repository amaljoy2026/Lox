#include "Lox.hpp"
#include "Scanner.hpp"
#include "Parser.hpp"
#include "Interpreter.hpp"
#include <iostream>
#include <fstream>
#include <sstream>

void Lox::Run(int argc, const char **argv) {
    if (argc > 2) {
        std::cout << "usage: lox [script]" << std::endl;
        exit(-1);
    } else if (argc == 2) {
        RunFile(argv[1]);
    } else {
        RunPrompt();
    }
}

void Lox::RunFile(const char *filename) {
    std::ifstream file(filename);
    std::stringstream buffer;
    _error.Reset();
    if (file.is_open()) {
        buffer << file.rdbuf();
        Execute(buffer.str());
        if (_error.HadError()) exit(-1);
    } else {
        std::cout << "could not open file " << filename << std::endl;
        exit(-1);
    }
}

void Lox::RunPrompt() {
    std::string line;
    while (1) {
        std::cout << ">> ";
        std::getline(std::cin, line);
        if (line == "quit") break;
        Execute(line);
        _error.Reset();
    }
}

void Lox::Execute(std::string source) {
    Scanner scanner{source, _error};
    Parser parser{scanner.ScanTokens(), _error};
    Interpreter interpreter{_error};
    auto statements = parser.Parse();
    interpreter.Interpret(statements);
    for (Stmt stmt : statements)
        delete stmt.Expersion;
}

