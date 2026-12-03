#include "data_structs/sparse_matrix.h"

#include <greatest.h>
#include "lang/memory.h"

static void
matrix_put_int_(Matrix_T* p_matrix, int row, int col, int value)
{
   /* No place for zeros in sparse matrix. */
   if (value == 0) {
     int* p_old;
     if (Matrix_get(p_matrix, row, col, (Object_T*) &p_old)) {
       Matrix_clear(p_matrix, row, col);
       FREE(p_old);
     }
     return;
   }

   int* p_i = ALLOC(sizeof(*p_i));
   *p_i = value;

   Matrix_put(p_matrix, row, col, (Object_T) p_i);
}

static void
matrix_get_int_(Matrix_T* p_matrix, int row, int col, int* p_value_out)
{
   int *p_i;
   if (!Matrix_get(p_matrix, row, col, (Object_T*) &p_i))
     *p_value_out = 0;
   else
     *p_value_out = *p_i;
}

static void
free_int_(void* p_i)
{
   FREE(p_i);
}

/* ______________________________________________________________________________ */

TEST simple_test(void)
{
  Matrix_T matrix = Matrix_new();

  int value = 42;
  matrix_put_int_(&matrix, 5, 5, value);

  int saved;
  matrix_get_int_(&matrix, 5, 5, &saved);

  ASSERT_EQ(value, saved);

  Matrix_destroy(&matrix, free_int_);
  PASS();
}

TEST put_clear_destroy(void)
{
  Matrix_T matrix = Matrix_new();

  matrix_put_int_(&matrix, 0, 3, 7);
  matrix_put_int_(&matrix, 2, 1, 8);
  matrix_put_int_(&matrix, 2, 3, 9);
  matrix_put_int_(&matrix, 2, 1, 0);

  int saved;
  matrix_get_int_(&matrix, 2, 1, &saved);
  ASSERT_EQ(0, saved);

  matrix_get_int_(&matrix, 2, 3, &saved);
  ASSERT_EQ(9, saved);

  matrix_get_int_(&matrix, 0, 3, &saved);
  ASSERT_EQ(7, saved);

  Matrix_destroy(&matrix, free_int_);
  ASSERT_EQ(nullptr, matrix);
  PASS();
}

GREATEST_MAIN_DEFS();
int main(int argc, char** argv)
{
  GREATEST_MAIN_BEGIN();
  RUN_TEST(simple_test);
  RUN_TEST(put_clear_destroy);
  GREATEST_MAIN_END();
}
