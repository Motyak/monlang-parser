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

#define unless(x) if(!(x))

namespace{

class LinuxArena {
  public:
    inline static std::byte* base_ptr = nullptr;
    inline static size_t capacity = 2ULL * 1024 * 1024 * 1024 /*2GB*/;
    inline static size_t offset = 0;

    LinuxArena() {
        ASSERT (this->base_ptr == nullptr);
        this->base_ptr = (std::byte*)mmap(NULL, capacity, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
        ASSERT (this->base_ptr != MAP_FAILED);
    }

    ~LinuxArena() {
        unless (this->base_ptr) return;
        unless (this->base_ptr != MAP_FAILED) return;
        munmap(this->base_ptr, this->capacity);
    }
};
__attribute__((init_priority(999)))
LinuxArena __arena__; // name only useful in debugging

} // end of anonymous namespace

// used by <mem-utils.h> alloc()
void* arena_alloc(size_t size_needed, size_t alignment) {
    using Arena = LinuxArena;
    void* ptr = Arena::base_ptr + Arena::offset;
    size_t space_left = Arena::capacity - Arena::offset;
    void* aligned_ptr = std::align(alignment, size_needed, ptr, space_left);
    ASSERT(aligned_ptr != nullptr);
    Arena::offset = ((std::byte*)aligned_ptr - Arena::base_ptr) + size_needed;
    return aligned_ptr;
}

#endif // INSTANCIATE_LINUX_ARENA_H
