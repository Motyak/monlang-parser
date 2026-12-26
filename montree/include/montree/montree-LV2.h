#ifndef MONTREE_LV2_H
#define MONTREE_LV2_H

#include <monlang-LV2/visitors/visitor.h>
#include <monlang-LV1/ast/visitors/visitor.h>

#include <utils/mystl/mystring.h>

namespace montree {
    my::string astToString(LV2::Ast_, int TAB_SIZE = 2);

    LV1::Ast buildLV1Ast(const my::string& tree);
}

#endif // MONTREE_LV2_H
