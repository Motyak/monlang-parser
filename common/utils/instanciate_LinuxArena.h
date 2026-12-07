/*
MAY ONLY BE INCLUDED IN MAIN.CPP / ENTRYPOINT

..in order for <mem-utils.h> alloc() to be used from individual cpp files

MUST BE INCLUDED BEFORE ANYTHING ELSE
*/

#ifndef INSTANCIATE_LINUX_ARENA_H
#define INSTANCIATE_LINUX_ARENA_H

#include <memory> // std::align
#include <cstddef>
#include <sys/mman.h>
#include <optional>
#include <iostream>

#if !__has_include(<utils/env-utils.h>)
    #error "Require tryenv() function from env-utils.h"
#endif
#include <utils/env-utils.h>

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

#define unless(x) if(!(x))

namespace{

class LinuxArena {
  public:
    inline static bool instanciated = false;
    inline static std::byte* base_ptr = nullptr;
    inline static size_t capacity = 0;
    inline static size_t offset = 0;

    LinuxArena(std::optional<size_t> capacity_MB = std::nullopt) {
        ASSERT (!this->instanciated);
        this->instanciated = true;
        this->capacity = capacity_MB.value_or(2048 /*2GB*/) * 1024 * 1024;
        unless (this->capacity > 0) return;
        this->base_ptr = (std::byte*)mmap(NULL, this->capacity, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
        ASSERT (this->base_ptr != MAP_FAILED);
    }

    ~LinuxArena() {
        unless (this->base_ptr) return;
        unless (this->base_ptr != MAP_FAILED) return;
        munmap(this->base_ptr, this->capacity);
    }
};
__attribute__((init_priority(999)))
LinuxArena __arena__(tryenv<size_t>("ARENA_CAPACITY_MB")); // name only useful in debugging

} // end of anonymous namespace

// used by <mem-utils.h> alloc()
void* arena_alloc(size_t size_needed, size_t alignment) {
    size_t space_left;
    void *ptr, *aligned_ptr;

    using Arena = LinuxArena;
    ASSERT (Arena::instanciated);
    unless (Arena::base_ptr != nullptr) goto FALLBACK; // means arena capacity is zero
    //                                                   (basically disabled at program start)
    ASSERT (Arena::base_ptr != MAP_FAILED);
    ptr = Arena::base_ptr + Arena::offset;
    space_left = Arena::capacity - Arena::offset;
    aligned_ptr = std::align(alignment, size_needed, ptr, space_left);
    unless (aligned_ptr != nullptr) goto FALLBACK; // means arena is filled
    Arena::offset = ((std::byte*)aligned_ptr - Arena::base_ptr) + size_needed;
    return aligned_ptr;

    FALLBACK:
    return ::operator new(size_needed, std::align_val_t{alignment});
}

#endif // INSTANCIATE_LINUX_ARENA_H
