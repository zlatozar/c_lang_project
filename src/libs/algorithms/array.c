#include "algorithms/array.h"
#include "lang/assert.h"

void
Array_minmax(int numlist[], int n, int* p_min_out, int* p_max_out)
{
  Require(n > 0);

  int min2, max2;
  if (n == 1) {
    *p_min_out = *p_max_out = numlist [0];

  } else if (n == 2) {
    if (numlist[0] < numlist[1]) {
      *p_min_out = numlist[0];
      *p_max_out = numlist[1];
    } else {
      *p_min_out = numlist[1];
      *p_max_out = numlist[0];
    }

  } else {
    Array_minmax(numlist, n / 2, p_min_out, p_max_out);
    Array_minmax(numlist + n / 2,  n - (n / 2), &min2, &max2);

    if (min2 < *p_min_out)
    { *p_min_out = min2; }

    if (max2 > *p_max_out)
    { *p_max_out = max2; }
  }
}
