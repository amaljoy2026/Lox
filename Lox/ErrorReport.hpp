#ifndef ERRORREPORT_HPP
#define ERRORREPORT_HPP

#include <string>

class ErrorReport
{
public:
    void Report(size_t line, std::string where, std::string message);
    void Report(std::string message);
    void Reset();
    bool HadError();
private:
    bool _had_error = false;
};

#endif // ERRORREPORT_HPP
