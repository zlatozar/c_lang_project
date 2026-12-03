/**
 * @file    list_stack.h
 * @brief   Stack ADT interface using list for implementation.
 */
#if !defined(DATA_STRUCTS_LSTACK_H)
#define DATA_STRUCTS_LSTACK_H

#include "lang/extend.h"

/**
 * @brief Handle to a stack kept in a singly linked list.
 *
 * Push and pop work on the head of the list, so both take constant time.
 * `LStack_destroy` and `LStack_free` free the stack itself, so do not use the handle
 * after either call. Clients use the handle only through the `LStack_` functions.
 */
typedef struct stack* LStack_T;

/**
 * @brief    Allocating space for the stack and initialize it to empty.
 */
[[nodiscard]] extern LStack_T LStack_new(void);

/**
 * @brief    Return `true` if empty otherwise `false`.
 */
extern bool LStack_is_empty(LStack_T stack);

/**
 * @brief    Push data onto stack.
 */
extern void LStack_push(LStack_T stack, Object_T data);

/**
 * @brief    Pop the top value of the stack and put in `p_data_out`.
 *
 * It is checked runtime error if empty stack is passed.
 * Client code should be responsible to free `pop`ed data.
 */
extern bool LStack_pop(LStack_T stack, Object_T* p_data_out);

/**
 * @brief    Return the value at the top of the stack without removing it.
 *
 * It is checked runtime error if empty stack is passed.
 * Client code should be responsible to free `pop`ed data.
 */
extern bool LStack_peel(LStack_T stack, Object_T* p_data_out);

/**
 * @brief    Destroy stack as free all left data.
 *
 * Use it if data stored in stack needs special way of freeing
 * otherwise use `LStack_free`.
 */
extern void LStack_destroy(LStack_T stack, free_data_FN free_data_fn);

/**
 * @brief    Free resources.
 *
 * It is good practice to destroy empty stack. If `stack` has left
 * elements warn message will be logged.
 */
extern void LStack_free(LStack_T stack);


#endif  /* DATA_STRUCTS_LSTACK_H */
