#ifndef MYMAP_H
#define MYMAP_H

#include <utils/mystl/common.h>

#include <map>

namespace my {
    // template <typename Key, typename Value, typename Hash = std::hash<Key>, typename KeyEqual = std::equal_to<Key>>
    template <typename Key, typename Value, typename Compare = std::less<>>
    using map = std::map<Key, Value, Compare, mystl::ArenaAllocator<std::pair<const Key, Value>>>;
}

#endif // MYMAP_H
