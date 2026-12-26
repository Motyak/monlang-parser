#ifndef AST_CONTINUE_STATEMENT_H
#define AST_CONTINUE_STATEMENT_H

#include <utils/mystl/mystring.h>

#include <cstddef>

struct ContinueStatement {
    static const my::string KEYWORD;

    size_t _tokenLeadingNewlines = 0;
    size_t _tokenIndentSpaces = 0;
    size_t _tokenLen = 0;
    size_t _tokenTrailingNewlines = 0;
    size_t _tokenId = 123456789;
    ContinueStatement() = default;
};

#endif // AST_CONTINUE_STATEMENT_H
