#ifndef AST_FUNCTION_CALL_H
#define AST_FUNCTION_CALL_H

#include <monlang-LV2/ast/Expression.h>

#include <utils/mystl/myvector.h>

struct FunctionCall {
    struct Argument {
        Expression expr;
        bool passByRef = false;

        size_t _tokenLen = 0;
        size_t _tokenId = 123456789;
        Argument() = default;
        Argument(const Expression&, bool = false);
    };

    Expression function;
    my::vector<Argument> arguments;

    size_t _tokenLen = 0;
    size_t _tokenId = 123456789;
    FunctionCall() = default;
    FunctionCall(const Expression&, const my::vector<Argument>&);
};

#endif // AST_FUNCTION_CALL_H
