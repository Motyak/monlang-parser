#ifndef IOSTREAM_UTILS_H
#define IOSTREAM_UTILS_H

#include <utils/mystl/mystring.h>

#include <iostream>

inline my::string slurp_stdin(bool repeatable=true) {
    auto res = my::string(
        std::istreambuf_iterator<char>(std::cin),
        std::istreambuf_iterator<char>()
    );

    if (repeatable) {
        std::cin.clear(); // reset EOF for std::istream
        std::clearerr(stdin); // reset EOF for std::FILE stream
    }

    return res;
}

#endif // IOSTREAM_UTILS_H
