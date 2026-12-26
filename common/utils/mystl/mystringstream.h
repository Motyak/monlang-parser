#ifndef MYSTRINGSTREAM_H
#define MYSTRINGSTREAM_H

#include <utils/mystl/common.h>

#include <sstream>

namespace my {
    using stringstream = std::basic_stringstream<char, std::char_traits<char>, mystl::ArenaAllocator<char>>;
}

#endif // MYSTRINGSTREAM_H
