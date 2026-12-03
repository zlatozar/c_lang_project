/**
 * @file    binary_tree.h
 * @brief   Binary tree ADT interface.
 */
#if !defined(DATA_STRUCTS_BINARY_TREE_H)
#define DATA_STRUCTS_BINARY_TREE_H

#include "lang/extend.h"

/**
 * @brief Node of a binary tree. Its fields are private to `binary_tree.c`.
 */
typedef struct tree_node btnode_t;

/**
 * @brief Handle to a binary tree: a pointer to its root node.
 *
 * An empty tree is `nullptr`, and every subtree is a tree on its own. Clients use
 * the handle only through the `BinTree_` functions.
 */
typedef btnode_t* BinTree_T;

/**
 * @brief Order in which `BinTree_traverse` visits the nodes.
 */
typedef enum {
  BINTREE_PRE_ORDER,   /*!< Node first, then its left and right subtree. */
  BINTREE_IN_ORDER,    /*!< Left subtree, then the node, then the right subtree. */
  BINTREE_POST_ORDER   /*!< Left and right subtree first, then the node. */
} order_et;

/**
 * Initialize an empty tree.
 */
[[nodiscard]] extern BinTree_T BinTree_new(void);

/**
 * Check if given tree is empty.
 */
extern bool BinTree_is_empty(BinTree_T btree);

/**
 * Allocate a new node and make that the root of a tree.
 */
extern void BinTree_make_root(BinTree_T* p_btree, Object_T data, BinTree_T left, BinTree_T right);

/**
 * Traverse a tree in preorder, postorder, or inorder using DFS.
 */
extern bool BinTree_traverse(BinTree_T btree, bool (*apply_fn)(Object_T), order_et order);

/**
 * @brief Delete an entire tree, calling `free_data_fn` with the data of each node.
 *
 * Uses a postorder traversal, so both subtrees are freed before their parent. The
 * recursion is as deep as the tree is high.
 *
 * @param[in,out] p_btree:      Tree to delete. Must not be `nullptr`. `*p_btree` is
 *                              set to `nullptr`.
 * @param[in]     free_data_fn: Frees the data of one node. If `nullptr`, the data is
 *                              left to the caller.
 */
extern void BinTree_destroy(BinTree_T* p_btree, free_data_FN free_data_fn);

/**
 * @brief Delete an entire tree but not the data stored in it.
 *
 * Same as `BinTree_destroy(p_btree, nullptr)`. Use it when the caller still owns
 * the data or frees it elsewhere.
 *
 * @param[in,out] p_btree: Tree to delete. Must not be `nullptr`. `*p_btree` is set to
 *                         `nullptr`.
 */
extern void BinTree_free(BinTree_T* p_btree);

#endif  /* DATA_STRUCTS_BINARY_TREE_H */
