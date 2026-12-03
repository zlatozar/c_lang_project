/**
 * @file     arena.h
 *
 * Memory-management interface and an implementation that uses arena-based
 * algorithms, which allocate memory from an arena and deallocate entire arenas
 * at once.
 */
#if !defined(LANG_ARENA_H)
#define LANG_ARENA_H

#include <stddef.h> /* size_t */
#include "lang/except.h"

/**
 * @brief    Opaque handle to an arena.
 *
 * Create it with `Arena_new` and release it with `Arena_dispose`.
 */
typedef struct arena* Arena_T;

/**
 * @brief    Raised by `Arena_new` when it can't allocate the arena.
 */
extern const Except_T Arena_NewFailed;

/**
 * @brief    Raised by `Arena_alloc` and `Arena_calloc` when they can't allocate a
 *           new chunk.
 */
extern const Except_T Arena_Failed;

/**
 * Allocates, initializes, and returns a new arena.
 *
 * @throw  `Arena_NewFailed` if can't allocate memory.
 */
[[nodiscard]] extern Arena_T  Arena_new(void);

/**
 * Allocates `nbytes` bytes in arena and returns a pointer to the first byte.
 * The bytes are uninitialized. It is a checked runtime error for `nbytes` to
 * be zero or greater than `PTRDIFF_MAX`. If `Arena_alloc` raises
 * `Arena_Failed`, file and line are reported as the offending source
 * coordinates.
 *
 * @throw  `Arena_Failed` if can't allocates memory.
 */
[[nodiscard]] extern void*  Arena_alloc (Arena_T arena, size_t nbytes, const char* file, int line);

/**
 * Allocates space in arena for an array of count elements, each occupying
 * `nbytes`, and returns a pointer to the first element. It is a checked runtime
 * error for `count` or `nbytes` to be zero, or for `count * nbytes` to be
 * greater than `PTRDIFF_MAX`. The elements are uninitialized. If
 * `Arena_calloc` raises `Arena_Failed`, file and line are reported as the
 * offending source coordinates.
 *
 * @throw  `Arena_Failed` if can't allocates memory.
 */
[[nodiscard]] extern void*  Arena_calloc(Arena_T arena, size_t count, size_t nbytes,
                                         const char* file, int line);

/**
 * Deallocates all of the space in *ap, deallocates the arena itself, and clears
 * `*p_arena`. It is a checked runtime error for `p_arena` or `*p_arena` to be null.
 */
extern void   Arena_dispose(Arena_T* p_arena);

/**
 * Deallocates all of the space in arena — all of the space allocated since
 * the last call to `Arena_free`.
 */
extern void   Arena_free(Arena_T arena);

#endif  /* LANG_ARENA_H */
