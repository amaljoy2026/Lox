#ifndef LOX_HPP
#define LOX_HPP

#include <string>
#include "ErrorReport.hpp"

class Lox
{
public:
    void Run(int argc, const char **argv);
private:
    void RunFile(const char *filename);
    void RunPrompt();
    void Execute(std::string source);
    ErrorReport _error;
};

#endif // LOX_HPP
