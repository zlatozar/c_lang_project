#include "lang/arena.h"

#include <string.h>    /* memset */

#include <greatest.h>

#define BLOCK_SIZE  64
#define BLOCK_COUNT 100

/* __________________________________________________________________________ */

TEST alloc_returns_usable_memory(void)
{
  Arena_T arena = Arena_new();

  for (int i = 0; i < BLOCK_COUNT; i++) {
    char* block = Arena_alloc(arena, BLOCK_SIZE, __FILE__, __LINE__);
    ASSERT(block != nullptr);
    memset(block, 'x', BLOCK_SIZE);
  }

  Arena_dispose(&arena);
  ASSERT_EQ(nullptr, arena);
  PASS();
}

TEST calloc_returns_zeroed_memory(void)
{
  Arena_T arena = Arena_new();
  int* numbers = Arena_calloc(arena, BLOCK_COUNT, sizeof *numbers, __FILE__, __LINE__);

  for (int i = 0; i < BLOCK_COUNT; i++) {
    ASSERT_EQ(0, numbers[i]);
  }

  Arena_dispose(&arena);
  PASS();
}

TEST arena_can_be_reused_after_free(void)
{
  Arena_T arena = Arena_new();

  ASSERT(Arena_alloc(arena, BLOCK_SIZE, __FILE__, __LINE__) != nullptr);
  Arena_free(arena);
  ASSERT(Arena_alloc(arena, BLOCK_SIZE, __FILE__, __LINE__) != nullptr);

  Arena_dispose(&arena);
  PASS();
}

GREATEST_MAIN_DEFS();
int main(int argc, char** argv)
{
  GREATEST_MAIN_BEGIN();
  RUN_TEST(alloc_returns_usable_memory);
  RUN_TEST(calloc_returns_zeroed_memory);
  RUN_TEST(arena_can_be_reused_after_free);
  GREATEST_MAIN_END();
}
