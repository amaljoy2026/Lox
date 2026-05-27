#ifndef LOXOBJ_HPP
#define LOXOBJ_HPP

#include <string>

enum LoxType {LOX_STRING, LOX_NUMBER, LOX_BOOL, LOX_NIL};

struct LoxObj
{
    LoxType ObjType = LoxType::LOX_NIL;
    std::string String = "";
    double Number = 0.0;
    bool Bool = false;
    std::string ToString() const;
    friend std::ostream& operator<<(std::ostream& os, const LoxObj& obj);
};

#endif // LOXOBJ_HPP
