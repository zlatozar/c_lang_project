/**
 * @file    heap.h
 * @brief   Heap ADT interface.
 */
#if !defined(DATA_STRUCTS_HEAP_H)
#define DATA_STRUCTS_HEAP_H

#include <stddef.h> /* size_t */
#include "lang/extend.h"

/**
 * @brief Handle to a heap of `Object_T` elements.
 *
 * It is a min-heap: element `0` is the smallest one by the `cmp_fn` passed to
 * `Heap_insert` and `Heap_delete`, so all calls on one heap must use the same
 * `cmp_fn`. Clients use the handle only through the `Heap_` functions.
 */
typedef struct heap* Heap_T;

/**
 * Initialize a heap by allocating the array.
 */
[[nodiscard]] extern Heap_T Heap_new(void);

/**
 * Return true if heap is an empty.
 */
extern bool Heap_is_empty(Heap_T heap);

/**
 * @brief    Insert data into heap.
 *
 * `cmp_fn` is a comparison function that returns a value less than 0 if its
 * first argument is less than its second, 0 if the arguments are equal.
 * Otherwise, `cmp_fn` returns a value greater than 0.
 */
extern void Heap_insert(Heap_T heap, Object_T data, cmp_data_FN cmp_fn);

/**
 * @brief    Delete element from heap.
 *
 * Store the data, from the deleted node in `p_data_out`. `cmp_fn` is a comparison
 * function that returns a value less than 0 if its first argument is less than
 * its second, 0 if the arguments are equal. Otherwise, `cmp_fn` returns a value
 * greater than 0.
 */
extern bool Heap_delete(Heap_T heap, size_t elm_idx, cmp_data_FN cmp_fn,
                        Object_T* p_data_out);

/**
 * Free the heap, calling `free_data_fn` with each element still stored in it.
 */
extern void Heap_destroy(Heap_T* p_heap, free_data_FN free_data_fn);

/**
 * @brief Free the heap but not the elements still stored in it.
 *
 * Same as `Heap_destroy(p_heap, nullptr)`. Use it when the caller still owns the
 * elements or frees them elsewhere.
 *
 * @param[in,out] p_heap: Heap to free. Must not be `nullptr`. `*p_heap` is set to
 *                        `nullptr`.
 */
extern void Heap_free(Heap_T* p_heap);


#endif  /* DATA_STRUCTS_HEAP_H */
