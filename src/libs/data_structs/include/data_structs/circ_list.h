/**
 * @file    circ_list.h
 * @brief   Circular List ADT interface.
 */
#if !defined(DATA_STRUCTS_CIRCULAR_LIST_H)
#define DATA_STRUCTS_CIRCULAR_LIST_H

#include <stddef.h>    /* size_t */
#include "list_rep.h"

/**
 * @brief    Create a new circular list.
 */
[[nodiscard]] extern CircList_T CircList_new(void);

/**
 * Return `true` if given circular list is an empty list,
 * `false` otherwise.
 */
extern bool CircList_is_empty(CircList_T circlist);

/**
 * Insert a new node containing data as first node after the given `p_circlist`
 * pointer. Expand in clockwise direction.
 */
extern void CircList_insert(CircList_T* p_circlist, Object_T data);

/**
 * Append a new node containing data, as the last item in `p_circlist`
 * Update `p_circlist` to point to the new last node. Expand counter clockwise.
 */
extern void CircList_append(CircList_T* p_circlist, Object_T data);

/**
 * Delete the first node in `p_circlist` and return the data in `p_data_out`.
 */
extern bool CircList_delete(CircList_T* p_circlist, Object_T* p_data_out);

/**
 * Call `apply_fn` with the DATA field of each node in `CircList_T`.
 * If `apply_fn` ever returns `false`, this function also returns `false`.
 * NOTE: Traverse circular list in clockwise direction.
 *   If you always `CircList_append` - traverse will do FIFO,
 *   if `CircList_insert` - LIFO.
 */
extern bool CircList_traverse(CircList_T circlist, bool (*apply_fn)(Object_T));

/**
 * Return the number `idx` node of `circlist`. The first node is 1. Note that if
 * you want to get the last node, number should be -1. If there aren't enough
 * nodes in the list or it is empty, return nullptr.
 */
extern node_t* CircList_nth(CircList_T circlist, int idx);

/**
 * @brief    Return each item of list in turn.
 *
 * Return nullptr after the last item has been returned. `last_return` is the
 * value that was returned last. Note that if `last_return` is nullptr, start
 * at the beginning of the given list.
 */
extern node_t* CircList_iterator(CircList_T circlist, const node_t* last_return);

/**
 * @brief    Number of list elements.
 */
extern size_t CircList_length(CircList_T circlist);

/**
 * @brief    Delete every node in the given list.
 *
 * Use it if data stored in list needs special way of freeing
 * otherwise use `CircList_free`.
 */
extern void CircList_destroy(CircList_T* p_circlist, free_data_FN free_data_fn);

/**
 * @brief    Delete every node in the given list but not the data stored in it.
 *
 * Same as `CircList_destroy(p_circlist, nullptr)`. Use it when the caller still
 * owns the data or frees it elsewhere.
 *
 * @param[in,out] p_circlist: List to delete. Must not be `nullptr`. `*p_circlist` is
 *                            set to `nullptr`.
 */
extern void CircList_free(CircList_T* p_circlist);

#endif  /* DATA_STRUCTS_CIRCULAR_LIST_H */
