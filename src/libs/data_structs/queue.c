#include "data_structs/queue.h"

#include "lang/assert.h"
#include "lang/memory.h"

/* ______________________________________________________________________________ */
/*                                                                        Locals  */

typedef struct node {
  Object_T datapointer;
  struct node* next;
} node_t;

#define DATA(p_node) ((p_node)->datapointer)
#define NEXT(p_node) ((p_node)->next)

struct queue {
  node_t* front;
  node_t* rear;
};

#define FRONT(p_queue) ((p_queue)->front)
#define REAR(p_queue)  ((p_queue)->rear)

static void
allocate_node_(Object_T data, node_t** pp_node_out)
{
  node_t* p_node;
  NEW(p_node);

  *pp_node_out = p_node;

  p_node->datapointer = data;
  p_node->next = nullptr;
}

static node_t*
iterator_(node_t* p_node, const node_t* last_return)
{
  return (last_return == nullptr) ? p_node : NEXT(last_return);
}

static void
free_node_(node_t** pp_node)
{
  FREE(*pp_node);
}

/* ______________________________________________________________________________ */

Queue_T
Queue_new(void)
{
  Queue_T queue;
  NEW(queue);

  FRONT(queue) = nullptr;
  REAR(queue) = nullptr;

  return queue;
}

bool
Queue_is_empty(Queue_T queue)
{
  Require(queue);
  return FRONT(queue) == nullptr;
}

void
Queue_add(Queue_T queue, Object_T data)
{
  Require(queue);

  node_t* new_node;
  allocate_node_(data, &new_node);

  if (Queue_is_empty(queue)) {
    FRONT(queue) = REAR(queue) = new_node;

  } else {
    NEXT(REAR(queue)) = new_node;
    REAR(queue) = new_node;
  }
}

bool
Queue_remove(Queue_T queue, Object_T* p_data_out)
{
  Require(queue);

  if (Queue_is_empty(queue))
  { return false; }

  node_t* front_node = FRONT(queue);
  *p_data_out = DATA(front_node);

  if (REAR(queue) == FRONT(queue)) {
    REAR(queue) = FRONT(queue) = nullptr;

  } else {
    FRONT(queue) = NEXT(front_node);
  }

  free_node_(&front_node);
  return true;
}

size_t
Queue_length(Queue_T queue)
{
  size_t accum = 0;
  const node_t* curr_node = nullptr;

  while ((curr_node = iterator_(FRONT(queue), curr_node)) != nullptr)
  { ++accum; }

  return accum;
}

/*
 * Recursively delete all connections then free each node's data if free
 * function is passed.
 */
void
Queue_destroy(Queue_T queue, free_data_FN free_data_fn)
{
  Require(queue);

  Object_T stale;
  while (Queue_remove(queue, &stale)) {
    if (free_data_fn == nullptr) {
      FREE(stale);

    } else {
      free_data_fn(stale);
    }
  }

  FREE(queue);
}

void
Queue_free(Queue_T queue)
{
  Queue_destroy(queue, nullptr);
}
