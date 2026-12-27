#ifndef PRECEDENCE_H
#define PRECEDENCE_H

#include <monlang-LV1/ast/Term.h>

#include <utils/mystl/mystring.h>
#include <utils/mystl/myvector.h>

enum Associativity {
    LEFT_ASSOCIATIVE,
    RIGHT_ASSOCIATIVE,
};

using Operators = my::vector<my::string>;
extern const my::vector<std::pair<Operators,Associativity>>
PRECEDENCE_TABLE;
extern const Operators
COMPOUND_ASSIGNMENT;


void fixPrecedence(Term&);

#endif // PRECEDENCE_H
