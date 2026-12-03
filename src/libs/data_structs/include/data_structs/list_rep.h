/**
 * @file    list_rep.h
 * @brief   List data structure.
 */
#if !defined(DATA_STRUCTS_LIST_REP_H)
#define DATA_STRUCTS_LIST_REP_H

#include "lang/extend.h"

/**
 * @brief Node of a singly linked list, shared by `List_T` and `CircList_T`.
 *
 * The fields are public so that clients can read the nodes that the list functions
 * return. Use `DATA` and `NEXT` instead of the field names.
 */
struct node {
  Object_T datapointer;   /*!< Client data stored in the node. */
  struct node* next;      /*!< Next node, `nullptr` at the end of a `List_T`. */
};

/**
 * @brief One node of a list.
 */
typedef struct node node_t;

/**
 * @brief Handle to a linear list: a pointer to its first node.
 *
 * `List_T` and `node_t*` are the same type. For readability, use `List_T` when you
 * mean the list as a whole and `node_t*` when you deal with one node. A node also
 * stands for the part of the list from it to the end. An empty list is `nullptr`.
 */
typedef node_t* List_T;

/**
 * @brief Handle to a circular list: a pointer to its last node.
 *
 * `NEXT` of the last node is the first node, so both ends are reached in constant
 * time. An empty list is `nullptr`.
 */
typedef node_t* CircList_T;

/**
 * @brief Data stored in a list node. It is an lvalue, so it can be assigned.
 *
 * @param[in] p_node: List node. Must not be `nullptr`.
 * @hideinitializer
 */
#define DATA(p_node) ((p_node)->datapointer)

/**
 * @brief Node that follows a list node. It is an lvalue, so it can be assigned.
 *
 * @param[in] p_node: List node. Must not be `nullptr`.
 * @hideinitializer
 */
#define NEXT(p_node) ((p_node)->next)

/* __________________________________________________________________________ */
/*                                                          Helper functions  */

/**
 * @brief Allocate an unlinked list node that holds `data`.
 *
 * Internal helper shared by the list modules. `NEXT` of the new node is `nullptr`.
 * The caller links the node into a list.
 *
 * @param[in]  data:        Client data to store. It is not copied.
 * @param[out] pp_node_out: Receives the new node.
 * @throw `Memory_Failed` if the node cannot be allocated.
 */
extern void List__allocate_node(Object_T data, node_t** pp_node_out);

/**
 * @brief Free one list node but not its data.
 *
 * Internal helper shared by the list modules. The caller must unlink the node first
 * and take care of its data.
 *
 * @param[in,out] pp_node: Node to free. `*pp_node` is set to `nullptr`.
 */
extern void List__free_node(node_t** pp_node);

#endif  /* DATA_STRUCTS_LIST_REP_H */
