#ifndef ARGS_UTILS_H
#define ARGS_UTILS_H

#include <utils/mystl/mystring.h>
#include <utils/mystl/myvector.h>

#include <utility>
#include <vector>
#include <string>

inline bool args_contain(int argc, char* argv[], const my::string& arg) {
    for (int i = 1; i < argc; ++i) {
        if (argv[i] == arg) {
            return true;
        }
    }
    return false;
}

inline std::pair<
    /* from start to sep (excluded) */
    my::vector<my::string>,
    /* from sep+1 to end (included) */
    my::vector<my::string>
>
split_args_in_two(int argc, char* argv[], const my::string& sep) {
    my::vector<my::string> left;
    my::vector<my::string> right;

    int i = 1;
    for (; i < argc; ++i) {
        if (argv[i] == sep) {
            ++i;
            break;
        }
        left.push_back(argv[i]);
    }

    for (; i < argc; ++i) {
        right.push_back(argv[i]);
    }

    return std::make_pair(left, right);
}

#endif // ARGS_UTILS_H
