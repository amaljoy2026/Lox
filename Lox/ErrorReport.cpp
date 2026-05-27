#include "ErrorReport.hpp"
#include <iostream>

void ErrorReport::Report(size_t line, std::string where, std::string message) {
    std::cout << "[line " << line 
    << "] error " << where << ": " << message << std::endl;
    _had_error = true;
}

void ErrorReport::Report(std::string message) {
    std::cout << message << std::endl;
}

void ErrorReport::Reset() {
    _had_error = false;
}

bool ErrorReport::HadError() {
    return _had_error;
}