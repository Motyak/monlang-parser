#ifndef LV2_AST_PROGRAM_H
#define LV2_AST_PROGRAM_H

#include <monlang-LV2/ast/Statement.h>

#include <utils/mystl/myvector.h>

namespace LV2
{

struct Program {
    my::vector<Statement> statements;

    size_t _tokenId = 123456789;
    Program() = default;
    Program(const my::vector<Statement>&);
};

} // LV2::

#endif // LV2_AST_PROGRAM_H
