#include "data_structs/double_list.h"

#include "lang/assert.h"
#include "lang/memory.h"
#include "logger/log.h"

/* __________________________________________________________________________ */
/*                                                                     Local  */

struct double_node {
  Object_T datapointer;
  struct double_node* next;
  struct double_node* prev;
};

#define DATA(p_node) ((p_node)->datapointer)
#define NEXT(p_node) ((p_node)->next)
#define PREV(p_node) ((p_node)->prev)

/* `pp_node_out` points to the position where the new node should be placed. */
static void
allocate_double_node_(Object_T data, doublenode_t** pp_node_out)
{
  doublenode_t* p_node;
  NEW(p_node);

  *pp_node_out = p_node;

  DATA(p_node) = data;
  NEXT(p_node) = nullptr;
  PREV(p_node) = nullptr;
}

static void
free_double_node_(doublenode_t** pp_node)
{
  FREE(*pp_node);
}

/* Delete given `p_node` from `p_list`. */
static void
delete_double_node_(DoubleList_T* p_list, doublenode_t* p_node)
{
  DoubleList_T prev, next;

  prev = PREV(p_node);
  next = NEXT(p_node);

  if (prev != nullptr)
  { NEXT(prev) = next; }

  if (next != nullptr)
  { PREV(next) = prev; }

  if (p_node == *p_list) {
    if (next != nullptr) {
      *p_list = next;

    } else {
      *p_list = prev;
    }
  }

  free_double_node_(&p_node);
}

/* __________________________________________________________________________ */

DoubleList_T
DoubleList_new(void)
{
  DoubleList_T list = nullptr;
  return list;
}

bool
DoubleList_is_empty(DoubleList_T list)
{
  return list == nullptr;
}

void
DoubleList_insert(DoubleList_T* p_list, Object_T data)
{
  Require(p_list);

  doublenode_t* new_node;
  allocate_double_node_(data, &new_node);

  if (DoubleList_is_empty(*p_list)) {
    PREV(new_node) = nullptr;
    NEXT(new_node) = nullptr;

  } else {
    NEXT(new_node) = *p_list;
    PREV(new_node) = PREV(*p_list);

    /* Is at the beginning or "somewhere" inside list. */
    PREV(*p_list) = new_node;
    if (PREV(new_node) != nullptr)
    { NEXT(PREV(new_node)) = new_node; }
  }

  *p_list = new_node;
}

void
DoubleList_append(DoubleList_T* p_list, Object_T data)
{
  doublenode_t* p_node;
  allocate_double_node_(data, &p_node);

  if (DoubleList_is_empty(*p_list)) {
    *p_list = p_node;

  } else {
    doublenode_t* last_node;
    for (last_node = *p_list; NEXT(last_node) != nullptr; ) {
      last_node = NEXT(last_node);
    }

    NEXT(last_node) = p_node;
    PREV(p_node) = last_node;
  }
}

size_t
DoubleList_length(DoubleList_T list)
{
  size_t n;
  for (n = 0; list != nullptr; list = NEXT(list))
  { n++; }

  return n;
}

doublenode_t*
DoubleList_nth(DoubleList_T list, int idx)
{
  Require(idx != 0);

  if (DoubleList_is_empty(list)) {
    return nullptr;
  }

  int iter = 1;
  doublenode_t* nth = list;

  if (idx > 0) {
    while (iter < idx && nth != nullptr) {
      nth = NEXT(nth);
      ++iter;
    }
    return nth;
  }

  /* For negative index we start from the end. */
  while (NEXT(nth) != nullptr) {
    nth = NEXT(nth);
  }

  iter = -1;
  while (iter > idx && nth != nullptr) {
    nth = PREV(nth);
    --iter;
  }

  return nth;
}

bool
DoubleList_delete_head(DoubleList_T* p_list, Object_T* p_data_out)
{
  if (DoubleList_is_empty(*p_list)) {
    Log_debug("Can't delete from empty double list.");
    return false;
  }

  *p_data_out = DATA(*p_list);
  delete_double_node_(p_list, *p_list /* Fist node in practice. */);

  return true;
}

bool
DoubleList_traverse(DoubleList_T list, bool (*apply_fn)(Object_T))
{
  Require(apply_fn);

  if (DoubleList_is_empty(list))
  { return true; }

  if (!(*apply_fn)(DATA(list))) {
    Log_error("Can't apply function.");
    return false;

  } else {
    return DoubleList_traverse(NEXT(list), apply_fn);
  }
}

/* `pp_start` could be used as beginning of double linked list. */
void
DoubleList_cut(DoubleList_T* p_list, doublenode_t** pp_start, doublenode_t** pp_end)
{
  Require(p_list);

  doublenode_t* p_start;
  doublenode_t* p_end;

  /* Keep the "original" pointers. */
  p_start = *pp_start;
  p_end = *pp_end;

  if (PREV(p_start))
  { NEXT(PREV(p_start)) = NEXT(p_end); }

  if (NEXT(p_end))
  { PREV(NEXT(p_end)) = PREV(p_start); }

  if (*p_list == p_start)
  { *p_list = NEXT(p_end); }

  PREV(p_start) = NEXT(p_end) = nullptr;
}

/* If `p_target` is the last node in a list then we splay two lists. */
void
DoubleList_paste(DoubleList_T* p_target, DoubleList_T* p_source)
{
  DoubleList_T target, source, lastnode;

  if (DoubleList_is_empty(*p_source)) {
    return;
  }

  if (DoubleList_is_empty(*p_target)) {
    *p_target = *p_source;

  } else {
    source = *p_source;
    target = *p_target;

    lastnode = DoubleList_nth(source, -1);

    NEXT(lastnode) = NEXT(target);
    if (NEXT(target) != nullptr)
    { PREV(NEXT(target)) = lastnode; }

    PREV(source) = target;
    NEXT(target) = source;
  }

  *p_source = nullptr;
}

void
DoubleList_destroy(DoubleList_T* p_list, free_data_FN free_data_fn)
{
  Require(p_list);

  /* First iteration will initialize it. */
  DoubleList_T next_tmp;
  for ( ; *p_list != nullptr; *p_list = next_tmp) {
    next_tmp = NEXT(*p_list);

    if (free_data_fn != nullptr) {
      free_data_fn(DATA(*p_list));
    }

    FREE(*p_list);
  }
}

void
DoubleList_free(DoubleList_T* p_list)
{
  DoubleList_destroy(p_list, nullptr);
}
