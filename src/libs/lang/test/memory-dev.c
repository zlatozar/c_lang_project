#include "lang/memory.h"

#include <stdint.h>
#include <greatest.h>
#include "lang/assert.h"

typedef struct {
  int a;
  int b;
} test_t;

typedef test_t* Test_T;

TEST allocate_macro(void)
{
  Test_T test;

  NEW(test);
  FREE(test);

  PASS();
}

TEST alloc_wrapped_size(void)
{
#if defined(NDEBUG)
  SKIPm("Preconditions are off in release build.");
#else
  size_t used = 3, wanted = 2;
  /* Not needed by the C standard, but GCC -Wclobbered does not know it. */
  volatile bool raised = false;

  // *INDENT-OFF*
  TRY
    void* ptr = ALLOC(wanted - used);
    FREE(ptr);
  CATCH(Precondition_Failed)
    raised = true;
  END_TRY;
  // *INDENT-ON*

  ASSERTm("A wrapped size must raise Precondition_Failed", raised);
  PASS();
#endif  /* NDEBUG */
}

TEST calloc_overflow(void)
{
#if defined(NDEBUG)
  SKIPm("Preconditions are off in release build.");
#else
  volatile bool raised = false;

  // *INDENT-OFF*
  TRY
    void* ptr = CALLOC(SIZE_MAX / 2, 4);
    FREE(ptr);
  CATCH(Precondition_Failed)
    raised = true;
  END_TRY;
  // *INDENT-ON*

  ASSERTm("An overflowed count * nbytes must raise Precondition_Failed", raised);
  PASS();
#endif  /* NDEBUG */
}

GREATEST_MAIN_DEFS();
int main(int argc, char** argv)
{
  GREATEST_MAIN_BEGIN();
  RUN_TEST(allocate_macro);
  RUN_TEST(alloc_wrapped_size);
  RUN_TEST(calloc_overflow);
  GREATEST_MAIN_END();
}
