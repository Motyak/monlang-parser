#ifndef AST_NUMERAL_H
#define AST_NUMERAL_H

#include <utils/mystl/mystring.h>

struct Numeral {
    my::string fmt; // original text
    my::string type; // int,hex,bin,oct,frac,pow,fix_only,per_only,fix_and_per
    /* individual part of the numeral */
    my::string int1; // used everywhere
    my::string int2; // used in 'pow and 'div
    my::string fixed; // used in 'fix_only and 'fix_and_per
    my::string periodic; // used in 'per_only and 'fix_and_per

    size_t _tokenLen = 0;
    size_t _tokenId = 123456789;
    size_t _groupNesting = 0; // special case, because can't be malformed
    Numeral() = default;
    Numeral(
        const my::string& fmt,
        const my::string& type,
        const my::string& int1,
        const my::string& int2,
        const my::string& fixed,
        const my::string& periodic
    );
};

#endif // AST_NUMERAL_H
