#ifndef AST_LIST_LITERAL_H
#define AST_LIST_LITERAL_H

#include <monlang-LV2/ast/Expression.h>

#include <utils/mystl/myvector.h>

#include <optional>
#include <any>

struct ListLiteral {
    struct Argument {
        std::optional<Expression> expr;

        Argument() = default;
        Argument(const Expression&);
    };
    my::vector<Argument> arguments;

    std::optional<std::any> _msbg = std::nullopt; // MultilineSquareBracketsGroup
    size_t _tokenLen = 0;
    size_t _tokenId = 123456789;
    ListLiteral() = default;
    ListLiteral(const my::vector<Argument>&);
};

#endif // AST_LIST_LITERAL_H
