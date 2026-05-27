#include "LoxObj.hpp"
#include <sstream>

std::string LoxObj::ToString() const {
    std::stringstream ss;
    switch (ObjType) {
        case LoxType::LOX_STRING:
            ss << "\"" << String << "\"";
            break;
        case LoxType::LOX_NUMBER:
            ss << Number; 
            break;
        case LoxType::LOX_BOOL:
            ss << Bool;
            break;
        case LoxType::LOX_NIL:
            ss << "nil";
            break;           
    }
    return ss.str();
}


std::ostream& operator<<(std::ostream& os, const LoxObj& obj) {
    os << obj.ToString();
    return os;
}