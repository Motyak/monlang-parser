#ifndef MYSTL_COMMON_H
#define MYSTL_COMMON_H

#include <utils/mem-utils.h> // arena_alloc()

#include <cstddef>

namespace mystl {

template <typename T>
struct ArenaAllocator {
    using value_type = T;

    ArenaAllocator() noexcept = default;
    template <typename U> constexpr ArenaAllocator(const ArenaAllocator<U>&) noexcept {}

    T* allocate(std::size_t n) {
        return static_cast<T*>(arena_alloc(n * sizeof(T), alignof(T)));
    }

    void deallocate(T*, std::size_t) noexcept {} // No-op : libéré par munmap

    bool operator==(const ArenaAllocator&) const noexcept { return true; }
    bool operator!=(const ArenaAllocator&) const noexcept { return false; } // useless starting from C++20
};

} // end of mystl::

#endif // MYSTL_COMMON_H
