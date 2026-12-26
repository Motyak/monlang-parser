#ifndef MEM_UTILS_H
#define MEM_UTILS_H

#include <cstddef>
#include <utility> // std::move
#include <new>

// must be defined in main.cpp / entrypoint..
// .. where the arena is instanciated
// (but will give an overridable default definition below)
void* arena_alloc(size_t size, size_t alignment);

#ifndef INSTANCIATE_LINUX_ARENA_H
    __attribute__((weak, noinline))
    void* arena_alloc(size_t size, size_t alignment) {
        return ::operator new(size, std::align_val_t{alignment});
    }
#endif

template<typename T, typename... Args>
inline __attribute__((always_inline))
T* alloc(Args&&... args) {
    void* ptr = arena_alloc(sizeof(T), alignof(T));
    return ::new (ptr) T(std::forward<Args>(args)...); // placement new
}

/*
new_ ne sera utilisé qu'avec des rvalue reference (valeur temp)
donc c'est d'office un T&&.

En revanche la macro move_to_heap ajoute le std::move() qui
est nécessaire quand on passe une variable (sinon ça ferait une
copie)
*/

struct __new_dummy {};

#define new_ __new_dummy{} *

template <class T>
inline __attribute__((always_inline))
T* operator*(__new_dummy, T&& x) {
    return alloc<T>(std::forward<T>(x));
}

// e.g.: auto* ptr = new_ int{123};

#define move_to_heap(x) move_to_heap(std::move(x))
template <typename T>
inline __attribute__((always_inline))
std::remove_cvref_t<T>* (move_to_heap)(T&& x) {
    return alloc<std::remove_cvref_t<T>>(std::forward<T>(x));
}

#endif // MEM_UTILS_H
