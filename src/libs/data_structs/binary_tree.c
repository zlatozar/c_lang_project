#include "data_structs/binary_tree.h"

#include "lang/memory.h"
#include "lang/assert.h"

struct tree_node {
  Object_T datapointer;
  BinTree_T left;
  BinTree_T right;
};

#define DATA(p_btnode)  ((p_btnode)->datapointer)
#define LEFT(p_btnode)  ((p_btnode)->left)
#define RIGHT(p_btnode) ((p_btnode)->right)

/* ______________________________________________________________________________ */
/*                                                                         Local  */

/*
 * Allocate a tree node and initialize the DATA field with data.
 */
static void
allocate_tree_node_(Object_T data, btnode_t** pp_btnode_out)
{
  btnode_t* newnode;
  NEW(newnode);

  *pp_btnode_out = newnode;

  DATA(newnode) = data;
  LEFT(newnode) = nullptr;
  RIGHT(newnode) = nullptr;
}

static void
free_tree_node_(btnode_t** pp_btnode)
{
  FREE(*pp_btnode);
}

/* __________________________________________________________________________ */

BinTree_T
BinTree_new(void)
{
  BinTree_T btree = nullptr;
  return btree;
}

bool
BinTree_is_empty(BinTree_T btree)
{
  return btree == nullptr;
}

/* Build like a LEGO. */
void
BinTree_make_root(BinTree_T* p_btree, Object_T data, BinTree_T left, BinTree_T right)
{
  if (!BinTree_is_empty(*p_btree)) {
    Require(0 && "Passed tree is not empty");
  }

  allocate_tree_node_(data, p_btree);

  LEFT(*p_btree) = left;
  RIGHT(*p_btree) = right;
}

static bool
preorder_traverse_(BinTree_T btree, bool (*apply_fn)(Object_T))
{
  Require(apply_fn);

  bool result;

  if (BinTree_is_empty(btree))
  { return true; }

  /* First process data. */
  result = apply_fn(DATA(btree));

  if (result) {
    result = preorder_traverse_(LEFT(btree), apply_fn);
  }

  if (result) {
    result = preorder_traverse_(RIGHT(btree), apply_fn);
  }

  return result;
}

static bool
inorder_traverse_(BinTree_T btree, bool (*apply_fn)(Object_T))
{
  Require(apply_fn);

  bool result;

  if (BinTree_is_empty(btree))
  { return true; }

  result = inorder_traverse_(LEFT(btree), apply_fn);

  /* Process data between. */
  if (result) {
    result = apply_fn(DATA(btree));
  }

  if (result) {
    result = inorder_traverse_(RIGHT(btree), apply_fn);
  }

  return result;
}

static bool
postorder_traverse_(BinTree_T btree, bool (*apply_fn)(Object_T))
{
  Require(apply_fn);

  bool result;

  if (BinTree_is_empty(btree))
  { return true; }

  result = postorder_traverse_(LEFT(btree), apply_fn);

  if (result) {
    result = postorder_traverse_(RIGHT(btree), apply_fn);
  }

  /* Process data at last. */
  if (result) {
    result = apply_fn(DATA(btree));
  }

  return result;
}

bool
BinTree_traverse(BinTree_T btree, bool (*apply_fn)(Object_T), order_et order)
{
  switch (order) {
    case BINTREE_PRE_ORDER:
      return preorder_traverse_(btree, apply_fn);

    case BINTREE_IN_ORDER:
      return inorder_traverse_(btree, apply_fn);

    case BINTREE_POST_ORDER:
      return postorder_traverse_(btree, apply_fn);

    default:
      Require(0 && "Unknown traverse order.");
  }

  return false;
}

/* Not tail recursive. */
void
BinTree_destroy(BinTree_T* p_btree, free_data_FN free_data_fn)
{
  if (!BinTree_is_empty(*p_btree)) {
    BinTree_destroy(&LEFT(*p_btree), free_data_fn);
    BinTree_destroy(&RIGHT(*p_btree), free_data_fn);

    if (free_data_fn != nullptr) {
      free_data_fn(DATA(*p_btree));
    }

    free_tree_node_(p_btree);
  }
}

void
BinTree_free(BinTree_T* p_btree)
{
  BinTree_destroy(p_btree, nullptr);
}
