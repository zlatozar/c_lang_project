/**
 * @file    queue.h
 * @brief   Queue ADT interface.
 */
#if !defined(DATA_STRUCTS_QUEUE_H)
#define DATA_STRUCTS_QUEUE_H

#include <stddef.h>     /* size_t */
#include "lang/extend.h"

/**
 * @brief Handle to a FIFO queue kept in a singly linked list.
 *
 * `Queue_add` puts data at the rear and `Queue_remove` takes it from the front, both
 * in constant time. `Queue_destroy` and `Queue_free` free the queue itself, so do
 * not use the handle after either call. Clients use the handle only through the
 * `Queue_` functions.
 */
typedef struct queue*  Queue_T;

/**
 * Initialize a list by setting the list pointer to nullptr.
 */
[[nodiscard]] extern Queue_T Queue_new(void);

/**
 * Return `true` if given queue is an empty queue, `false` otherwise.
 */
extern bool Queue_is_empty(Queue_T queue);

/**
 * Add given data to the queue.
 */
extern void Queue_add(Queue_T queue, Object_T data);

/**
 * Remove a value from queue and put it in `p_data_out`.
 */
extern bool Queue_remove(Queue_T queue, Object_T* p_data_out);

/**
 * @brief    Number of list elements.
 */
extern size_t Queue_length(Queue_T queue);

/**
 * @brief    Delete every node in the given queue.
 *
 * Use it if data stored in list needs special way of freeing
 * otherwise use `Queue_free`.
 */
extern void Queue_destroy(Queue_T queue, free_data_FN free_data_fn);

/**
 * @brief    Frees occupied memory.
 */
extern void Queue_free(Queue_T queue);

#endif  /* DATA_STRUCTS_QUEUE_H */
