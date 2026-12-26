#ifndef AST_SPECIAL_SYMBOL_H
#define AST_SPECIAL_SYMBOL_H

#include <utils/mystl/mystring.h>

struct SpecialSymbol {
    my::string name;

    size_t _tokenLen = 0;
    size_t _tokenId = 123456789;
    size_t _groupNesting = 0; // special case, because can't be malformed
    SpecialSymbol() = default;
    SpecialSymbol(const my::string&);
};

#endif // AST_SPECIAL_SYMBOL_H
