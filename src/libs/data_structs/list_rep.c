#include "data_structs/list_rep.h"

#include "lang/memory.h"

/* `pp_node_out` points to the position where the new node should be placed. */
void
List__allocate_node(Object_T data, node_t** pp_node_out)
{
  node_t* p_node;
  NEW(p_node);

  *pp_node_out = p_node;

  DATA(p_node) = data;
  NEXT(p_node) = nullptr;
}

void
List__free_node(node_t** pp_node)
{
  FREE(*pp_node);
}
