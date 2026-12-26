#ifndef MYSTRING_H
#define MYSTRING_H

#include <utils/mystl/common.h>

#include <string>

namespace my {
    using string = std::basic_string<char, std::char_traits<char>, mystl::ArenaAllocator<char>>;
}

#endif // MYSTRING_H
