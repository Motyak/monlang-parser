/*
Need to declare extern LinuxArena g_arena in main.cpp / entrypoint
in order to be used from <mem-utils> in other cpp files
*/

#ifndef LINUX_ARENA_H
#define LINUX_ARENA_H

#include <utility> // std::move
#include <cstddef>
#include <sys/mman.h>
#include <utility>
#include <iostream>

#ifndef ASSERT
#define ASSERT(condition) \
    do { \
        if (!(condition)) { \
            std::cerr << "Assertion `" #condition "` failed in " << __FILE__ \
                    << " line " << __LINE__ << std::endl; \
            std::terminate(); \
        } \
    } while (false)
#endif // ASSERT

class LinuxArena {
  public:
    static bool instanciated; // init to false

    std::byte* base_ptr = nullptr;
    size_t capacity = 2ULL * 1024 * 1024 * 1024 /*2GB*/;
    size_t offset = 0;

    LinuxArena() {
        ASSERT (!LinuxArena::instanciated);
        LinuxArena::base_ptr = (std::byte*)mmap(NULL, capacity, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
        ASSERT (LinuxArena::base_ptr != MAP_FAILED);
    }

    ~LinuxArena() {
        munmap(this->base_ptr, this->capacity);
    }

    template<typename T, typename... Args>
    T* alloc(Args&&... args) {
        size_t size_needed = sizeof(T);
        size_t alignment = alignof(T);

        void* ptr = this->base_ptr + this->offset;
        size_t space_left = this->capacity - this->offset;
        void* aligned_ptr = std::align(alignment, size_needed, ptr, space_left);

        ASSERT (aligned_ptr);

        this->offset = (static_cast<std::byte*>(aligned_ptr) - this->base_ptr) + size_needed;
        return new (aligned_ptr) T(std::forward<Args>(args)...);
    }
};

bool LinuxArena::instanciated = false;

#endif // LINUX_ARENA_H
