/*
Require the main.cpp / entrypoint to include <LinuxArena_instanciate.h>
in order to instanciate the arena used for dynamic memory allocation
as well as the alloc() function
*/

#ifndef MEM_UTILS_H
#define MEM_UTILS_H

extern LinuxArena g_arena;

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
[[nodiscard]] inline __attribute__((always_inline))
T* operator*(__new_dummy, T&& x) {
    return alloc<T>(std::forward<T>(x));
}

// e.g.: auto* ptr = new_ int{123};

#define move_to_heap(x) move_to_heap(std::move(x))
template <typename T>
T* (move_to_heap)(T&& obj) {
    return alloc<T>(std::forward<T>(x));
}

#endif // MEM_UTILS_H
