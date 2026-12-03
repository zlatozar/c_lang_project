#include "algorithms/array.h"

#include <greatest.h>

/* __________________________________________________________________________ */

TEST minmax_of_one_element(void)
{
  int numbers[] = { 7 };
  int min = 0;
  int max = 0;

  Array_minmax(numbers, 1, &min, &max);

  ASSERT_EQ(7, min);
  ASSERT_EQ(7, max);
  PASS();
}

TEST minmax_of_unsorted_array(void)
{
  int numbers[] = { 3, -2, 9, 0, 9, -5, 4 };
  int min = 0;
  int max = 0;

  Array_minmax(numbers, (int)(sizeof numbers / sizeof numbers[0]), &min, &max);

  ASSERT_EQ(-5, min);
  ASSERT_EQ(9, max);
  PASS();
}

GREATEST_MAIN_DEFS();
int main(int argc, char** argv)
{
  GREATEST_MAIN_BEGIN();
  RUN_TEST(minmax_of_one_element);
  RUN_TEST(minmax_of_unsorted_array);
  GREATEST_MAIN_END();
}
