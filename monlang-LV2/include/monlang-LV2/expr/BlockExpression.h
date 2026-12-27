#ifndef BLOCK_EXPRESSION_H
#define BLOCK_EXPRESSION_H

#include <monlang-LV2/ast/expr/BlockExpression.h>

#include <monlang-LV2/common.h>
#include <monlang-LV2/Statement.h>

#include <monlang-LV1/ast/Word.h>

#include <utils/stub-ctor.h>
#include <utils/mystl/myvector.h>

template <>
struct MayFail_<BlockExpression> {
    my::vector<MayFail<Statement_>> statements;

    bool _stub = false;
    bool _oneline = false;
    size_t _tokenLen = 0;
    size_t _tokenId = 123456789;
    size_t _groupNesting = 0;
    bool _dollars = false;
    MayFail_() = default;
    explicit MayFail_(_dummy_stub); // sets _stub to true
    explicit MayFail_(const my::vector<MayFail<Statement_>>&);

    explicit MayFail_(BlockExpression);
    explicit operator BlockExpression() const;
};

bool peekBlockExpression(const Word&);

MayFail<MayFail_<BlockExpression>> buildBlockExpression(const Word&);

#endif // BLOCK_EXPRESSION_H
