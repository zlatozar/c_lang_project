#include "data_structs/sparse_matrix.h"

#include "lang/memory.h"
#include "lang/assert.h"

struct matrix_node {
  int row, column;
  Object_T datapointer;
  Matrix_T nextrow, prevrow;
  Matrix_T nextcol, prevcol;
};

#define ROW(p_matrix)     ((p_matrix)->row)
#define NEXTROW(p_matrix) ((p_matrix)->nextrow)
#define PREVROW(p_matrix) ((p_matrix)->prevrow)

#define DATA(p_matrix)    ((p_matrix)->datapointer)

#define COL(p_matrix)     ((p_matrix)->column)
#define NEXTCOL(p_matrix) ((p_matrix)->nextcol)
#define PREVCOL(p_matrix) ((p_matrix)->prevcol)

/* ______________________________________________________________________________ */
/*                                                                         Local  */

typedef enum { CREATE_HEADER, FIND_HEADER } oper_type_et;

static void
allocate_matrix_node_(int row, int col, Object_T data, Matrix_T* p_matrix_out)
{
  Matrix_T matrix;
  NEW(matrix);

  *p_matrix_out = matrix;

  ROW(matrix) = row;
  COL(matrix) = col;
  DATA(matrix) = data;

  NEXTROW(matrix) = nullptr;
  PREVROW(matrix) = nullptr;
  NEXTCOL(matrix) = nullptr;
  PREVCOL(matrix) = nullptr;
}

static void
free_matrix_node_(mnode_t** pp_mnode)
{
  FREE(*pp_mnode);
}

/* Free a chain of nodes linked through NEXTCOL, starting at `p_node`. */
static void
free_row_(mnode_t* p_node, free_data_FN free_data_fn)
{
  while (p_node != nullptr) {
    mnode_t* next_tmp = NEXTCOL(p_node);

    if (free_data_fn != nullptr && DATA(p_node) != nullptr) {
      free_data_fn(DATA(p_node));
    }

    free_matrix_node_(&p_node);
    p_node = next_tmp;
  }
}

/* Find the existing column node <= col. */
static Matrix_T
get_previous_column_(Matrix_T* p_matrix_head, int col)
{
  mnode_t* p_node;

  for (p_node = *p_matrix_head; COL(p_node) <= col && NEXTCOL(p_node) != nullptr; )
  { p_node = NEXTCOL(p_node); }

  return (COL(p_node) > col) ? PREVCOL(p_node) : p_node;
}

static Matrix_T
get_previous_row_(Matrix_T* p_matrix_head, int row)
{
  mnode_t* p_node;

  for (p_node = *p_matrix_head; ROW(p_node) <= row && NEXTROW(p_node) != nullptr; )
  { p_node = NEXTROW(p_node); }

  return (ROW(p_node) > row) ? PREVROW(p_node) : p_node;
}

/*
 * Find a specific column header node. If it doesn't exist, optionally create it
 * depending on `header_oper`. If `header_oper` is FIND_HEADER, return
 * FALSE if it doesn't exist. If `header_oper` is CREATE_HEADER, create the
 * header, add it to the linked list of headers, and return that new node.
 */
static bool
find_col_head_(oper_type_et header_oper, Matrix_T* p_matrix, int col, mnode_t** pp_headernode_out)
{
  Matrix_T header;
  header = get_previous_column_(p_matrix, col);

  if (COL(header) == col) {
    *pp_headernode_out = header;
    return true;

  } else if (header_oper == FIND_HEADER) {
    *pp_headernode_out = nullptr;
    return false;

  } else { /* Create header. */
    Matrix_T newhead;
    allocate_matrix_node_(-1, col, nullptr, &newhead);

    NEXTCOL(newhead) = NEXTCOL(header);

    if (NEXTCOL(header) != nullptr) {
      PREVCOL(NEXTCOL(header)) = newhead;
    }

    PREVCOL(newhead) = header;
    NEXTCOL(header) = newhead;
    *pp_headernode_out = newhead;

    return true;
  }

  /* Just in case. */
  return false;
}

/*
 * Find a specific row header node. If it doesn't exist, optionally create it
 * depending on `header_oper`. If `header_oper` is FIND_HEADER, return false if
 * it doesn't exist. If `header_oper` is CREATE_HEADER, create the header, add
 * it to the linked list of headers, and return that new node.
 */
static bool
find_row_head_(oper_type_et header_oper, Matrix_T* p_matrix, int row, mnode_t** pp_headernode_out)
{
  Matrix_T header;
  header = get_previous_row_(p_matrix, row);

  if (ROW(header) == row) {
    *pp_headernode_out = header;
    return true;

  } else if (header_oper == FIND_HEADER) {
    *pp_headernode_out = nullptr;
    return false;

  } else { /* Create header. */
    Matrix_T newhead;
    allocate_matrix_node_(row, -1, nullptr, &newhead);

    NEXTROW(newhead) = NEXTROW(header);
    if (NEXTROW(header) != nullptr)
    { PREVROW(NEXTROW(header)) = newhead; }

    PREVROW(newhead) = header;
    NEXTROW(header) = newhead;
    *pp_headernode_out = newhead;

    return true;
  }

  return false;
}

/* ______________________________________________________________________________ */

Matrix_T
Matrix_new(void)
{
  Matrix_T new_matrix;
  allocate_matrix_node_(-1, -1, nullptr, &new_matrix);

  return new_matrix;
}

void
Matrix_put(Matrix_T* p_matrix, int row, int col, Object_T value)
{
  Require(row >= 0);
  Require(col >= 0);

  Matrix_T colheader, rowheader;
  Matrix_T colprev, rowprev;
  Matrix_T newnode;

  find_col_head_(CREATE_HEADER, p_matrix, col, &colheader);
  find_row_head_(CREATE_HEADER, p_matrix, row, &rowheader);

  /* Insert in column list. */
  colprev = get_previous_column_(&rowheader, col);

  if (COL(colprev) == col) {
    DATA(colprev) = value;
    return;
  }

  /* Allocate last, so that a failure above has nothing to free. */
  allocate_matrix_node_(row, col, value, &newnode);

  NEXTCOL(newnode) = NEXTCOL(colprev);
  if (NEXTCOL(newnode) != nullptr) {
    PREVCOL(NEXTCOL(newnode)) = newnode;
  }
  PREVCOL(newnode) = colprev;
  NEXTCOL(colprev) = newnode;

  /* Insert in row list. */
  rowprev = get_previous_row_(&colheader, row);

  NEXTROW(newnode) = NEXTROW(rowprev);
  if (NEXTROW(newnode) != nullptr) {
    PREVROW(NEXTROW(newnode)) = newnode;
  }

  PREVROW(newnode) = rowprev;
  NEXTROW(rowprev) = newnode;
}

bool
Matrix_get(Matrix_T* p_matrix, int row, int col, Object_T* p_value_out)
{
  Require(row >= 0);
  Require(col >= 0);

  Matrix_T colheader;
  Matrix_T rowprev;

  if (!find_col_head_(FIND_HEADER, p_matrix, col, &colheader)) {
    return false;
  }

  rowprev = get_previous_row_(&colheader, row);

  if (ROW(rowprev) != row)
  { return false; }

  *p_value_out = DATA(rowprev);
  return true;
}

bool
Matrix_clear(Matrix_T* p_matrix, int row, int col)
{
  Require(row >= 0);
  Require(col >= 0);

  mnode_t* element;
  mnode_t* colheader;

  if (!find_col_head_(FIND_HEADER, p_matrix, col, &colheader)) {
    return false;
  }

  element = get_previous_row_(&colheader, row);
  if (ROW(element) != row)
  { return false; }

  NEXTROW(PREVROW(element)) = NEXTROW(element);
  if (NEXTROW(element) != nullptr)
  { PREVROW(NEXTROW(element)) = PREVROW(element); }

  NEXTCOL(PREVCOL(element)) = NEXTCOL(element);
  if (NEXTCOL(element) != nullptr)
  { PREVCOL(NEXTCOL(element)) = PREVCOL(element); }

  free_matrix_node_(&element);

  return true;
}

/*
 * Every value node sits in exactly one row list, so freeing each row list
 * (row header included) frees all values once. The header row, which starts
 * at the matrix node itself, holds the column headers.
 */
void
Matrix_destroy(Matrix_T* p_matrix, free_data_FN free_data_fn)
{
  Require(p_matrix);

  mnode_t* rowheader = NEXTROW(*p_matrix);
  while (rowheader != nullptr) {
    mnode_t* next_tmp = NEXTROW(rowheader);
    free_row_(rowheader, free_data_fn);
    rowheader = next_tmp;
  }

  free_row_(*p_matrix, nullptr);
  *p_matrix = nullptr;
}

void
Matrix_free(Matrix_T* p_matrix)
{
  Matrix_destroy(p_matrix, nullptr);
}
