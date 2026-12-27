#ifndef AST_MAP_LITERAL_H
#define AST_MAP_LITERAL_H

#include <monlang-LV2/ast/Expression.h>

#include <utils/mystl/myvector.h>

#include <optional>
#include <any>

struct MapLiteral {
    struct Argument {
        struct Pair {
            Expression key;
            Expression value;
        };
        std::optional<Pair> pair;

        Argument() = default; // empty arg
        Argument(const Expression&, const Expression&);
    };
    my::vector<Argument> arguments;

    std::optional<std::any> _msbg = std::nullopt; // MultilineSquareBracketsGroup
    size_t _tokenLen = 0;
    size_t _tokenId = 123456789;
    MapLiteral() = default;
    MapLiteral(const my::vector<Argument>&);
};

#endif // AST_MAP_LITERAL_H
