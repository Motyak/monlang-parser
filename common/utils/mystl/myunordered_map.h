#ifndef MYUNORDERED_MAP_H
#define MYUNORDERED_MAP_H

#include <utils/mystl/common.h>
#include <unordered_map>
#include <functional>

namespace my {
    template <typename K, typename V, typename Hash = std::hash<K>, typename KeyEqual = std::equal_to<K>>
    using unordered_map = std::unordered_map<
        K, V, Hash, KeyEqual,
        mystl::ArenaAllocator<std::pair<const K, V>>
    >;
}

#endif // MYUNORDERED_MAP_H
