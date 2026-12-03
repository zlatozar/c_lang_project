/**
 * @file    double_list.h
 * @brief   Double linked List ADT interface.
 */
#if !defined(DATA_STRUCTS_DOUBLE_LIST_H)
#define DATA_STRUCTS_DOUBLE_LIST_H

#include <stddef.h>      /* size_t */
#include "lang/extend.h"

/**
 * @brief Node of a doubly linked list.
 *
 * Each node holds one data pointer and links to the next and the previous node. The
 * fields are private to `double_list.c`, so clients only pass node pointers around,
 * for example the result of `DoubleList_nth` to `DoubleList_cut`.
 */
typedef struct double_node doublenode_t;

/**
 * @brief Handle to a doubly linked list: a pointer to any of its nodes.
 *
 * The node is not always the first one. `DoubleList_length`, `DoubleList_traverse`
 * and `DoubleList_destroy` start at that node and go forward, so they do not see the
 * nodes before it. An empty list is `nullptr`. Clients use the handle only through
 * the `DoubleList_` functions.
 */
typedef doublenode_t* DoubleList_T;

/**
 * @brief    Create a new double linked list.
 */
[[nodiscard]] extern DoubleList_T DoubleList_new(void);

/**
 * Return `true` if given list is an empty list, `false` otherwise.
 */
extern bool DoubleList_is_empty(DoubleList_T list);

/**
 * Insert a new node containing data as the first item in `p_list`.
 *
 * Note that `p_list` could point at any element of the list, not
 * just beginning of the list.
 */
extern void DoubleList_insert(DoubleList_T* p_list, Object_T data);

/**
 * Append a new node containing data as the last item in list.
 */
extern void DoubleList_append(DoubleList_T* p_list, Object_T data);

/**
 * @brief    Number of double list elements.
 */
extern size_t DoubleList_length(DoubleList_T list);

/**
 * @brief    Returns the node at position `idx` in `list`.
 *
 * A positive `idx` counts forward from the node `list` points to, which is 1. A
 * negative `idx` counts back from the last node, which is -1, and can reach nodes
 * before `list`. It is a checked runtime error for `idx` to be 0.
 *
 * @param[in]  list: The list. May be empty.
 * @param[in]  idx: Position of the node, not 0.
 * @return     The node, or `nullptr` if the list is empty or too short.
 */
extern doublenode_t* DoubleList_nth(DoubleList_T list, int idx);

/**
 * Delete the first node in `*p_list` and return pointer to deleted DATA in
 * `p_data_out` if operation succeed otherwise `false`. It is checked runtime error
 * if given list is empty. Client should take care to free memory of the
 * returned data.
 */
extern bool DoubleList_delete_head(DoubleList_T* p_list, Object_T* p_data_out);

/**
 * Call `apply_fn` with the DATA field of each node in `List_T`.
 * If `apply_fn` ever returns `false`, this function also returns `false`.
 */
extern bool DoubleList_traverse(DoubleList_T list, bool (*apply_fn)(Object_T));

/**
 * Extract the range of nodes `*pp_start` -- `*pp_end` including from given double
 * list. `*pp_start` points to the first element of the double linked list so it
 * presents a double linked list.
 */
extern void DoubleList_cut(DoubleList_T* p_list, doublenode_t** pp_start, doublenode_t** pp_end);

/**
 * Take `p_source` and put it after `p_target` pointer. Assumes `p_source` is
 * the first node in the list that should be paste it.
 */
extern void DoubleList_paste(DoubleList_T* p_target, DoubleList_T* p_source);

/**
 * @brief    Delete every node in the given list.
 *
 * Use it if data stored in list needs special way of freeing
 * otherwise use `DoubleList_free`.
 */
extern void DoubleList_destroy(DoubleList_T* p_list, free_data_FN free_data_fn);

/**
 * @brief    Free occupied memory.
 */
extern void DoubleList_free(DoubleList_T* p_list);

#endif  /* DATA_STRUCTS_DOUBLE_LIST_H */
