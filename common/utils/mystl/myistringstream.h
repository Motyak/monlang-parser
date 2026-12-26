#ifndef MYISTRINGSTREAM_H
#define MYISTRINGSTREAM_H

#include <utils/mystl/common.h>

#include <sstream>

namespace my {
    using istringstream = std::basic_istringstream<char, std::char_traits<char>, mystl::ArenaAllocator<char>>;
}

#endif // MYISTRINGSTREAM_H
