#ifndef AST_TYPE_DEFINITION_H
#define AST_TYPE_DEFINITION_H

#include <monlang-LV2/ast/expr/Symbol.h>

#include <utils/mystl/mystring.h>
#include <utils/mystl/myvector.h>

#include <vector>

struct TypeDefinition {
    static const my::string KEYWORD;

    Symbol type;
    my::vector<Symbol> subtypes;

    size_t _tokenLeadingNewlines = 0;
    size_t _tokenIndentSpaces = 0;
    size_t _tokenLen = 0;
    size_t _tokenTrailingNewlines = 0;
    size_t _tokenId = 123456789;
    TypeDefinition() = default;
    TypeDefinition(const Symbol&, const my::vector<Symbol>&);
};

#endif // AST_TYPE_DEFINITION_H
