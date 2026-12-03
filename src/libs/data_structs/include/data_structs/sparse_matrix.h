/**
 * @file    sparse_matrix.h
 * @brief   Sparse matrix ADT interface.
 */
#if !defined(DATA_STRUCTS_SPARSE_MATRIX_H)
#define DATA_STRUCTS_SPARSE_MATRIX_H

#include "lang/extend.h"

/**
 * @brief Node of a sparse matrix. Its fields are private to `sparse_matrix.c`.
 */
typedef struct matrix_node mnode_t;

/**
 * @brief Handle to a sparse matrix: a pointer to its head node at `[-1, -1]`.
 *
 * Only the cells that were set take memory. The head node starts a list of column
 * headers and a list of row headers. Each value node is linked into the list of
 * its row and the list of its column. Header nodes hold `nullptr` data. Clients use
 * the handle only through the `Matrix_` functions.
 */
typedef mnode_t* Matrix_T;

/**
 * Create a matrix by allocating the matrix header node [-1, -1].
 */
[[nodiscard]] extern Matrix_T Matrix_new(void);

/**
 * p_matrix[row][col] = value;
 *   This is done by locating correct position in the column list
 *   and the row list and inserting the new node (containing value)
 *   in the correct position in each of those lists.
 */
extern void Matrix_put(Matrix_T* p_matrix, int row, int col, Object_T value);

/**
 * Set `p_value_out` to the value at p_matrix[row][col].
 */
extern bool Matrix_get(Matrix_T* p_matirx, int row, int col, Object_T* p_value_out);

/**
 * Free the space used by p_matrix[row][col]. This assumes the
 * application has already freed the space used by the DATA field!
 */
extern bool Matrix_clear(Matrix_T* p_matrix, int row, int col);

/**
 * Free the matrix, calling `free_data_fn` with each value still stored in it.
 */
extern void Matrix_destroy(Matrix_T* p_matrix, free_data_FN free_data_fn);

/**
 * @brief Free the matrix but not the values still stored in it.
 *
 * Same as `Matrix_destroy(p_matrix, nullptr)`. Use it when the caller still owns
 * the values or frees them elsewhere.
 *
 * @param[in,out] p_matrix: Matrix to free. Must not be `nullptr`. `*p_matrix` is set
 *                          to `nullptr`.
 */
extern void Matrix_free(Matrix_T* p_matrix);

#endif  /* DATA_STRUCTS_SPARSE_MATRIX_H */
