/**
 * @file     memory.c
 * @brief    Plain malloc and free, used in release and sanitizer builds.
 *
 * Nothing special just good practices and an exception
 * `Memory_Failed` is thrown if problem occurs.
 */
#if defined(NDEBUG) || defined(MEMORY_USE_MALLOC)

#include "lang/memory.h"

#include <stdint.h>       /* PTRDIFF_MAX                   */
#include <stdlib.h>       /* malloc, calloc, realloc, free */
#include "lang/assert.h"

/* Initialize GLOBAL. Could be thrown from anywhere. */
const Except_T Memory_Failed = { "Memory allocation failed" };

void*
Memory_alloc(size_t nbytes, const char* file, int line)
{
  /* A negative size converted to `size_t` is greater than PTRDIFF_MAX. */
  Require(nbytes > 0 && nbytes <= PTRDIFF_MAX);

  void* ptr = malloc(nbytes);

  if (ptr == nullptr) {
    if (file == nullptr)
    { THROW(Memory_Failed); }
    else
    { Except_throw(&Memory_Failed, file, line); }
  }

  return ptr;
}

void*
Memory_calloc(size_t count, size_t nbytes, const char* file, int line)
{
  Require(nbytes > 0 && nbytes <= PTRDIFF_MAX);
  Require(count > 0 && count <= PTRDIFF_MAX / nbytes);

  void* ptr = calloc(count, nbytes);

  if (ptr == nullptr) {
    if (file == nullptr)
    { THROW(Memory_Failed); }
    else
    { Except_throw(&Memory_Failed, file, line); }
  }
  return ptr;
}

void*
Memory_resize(void* ptr, size_t nbytes, const char* file, int line)
{
  Require(ptr);
  Require(nbytes > 0 && nbytes <= PTRDIFF_MAX);

  void* tmp;
  tmp = realloc(ptr, nbytes);

  if (tmp == nullptr) {
    free(ptr);
    ptr = nullptr;

    if (file == nullptr)
    { THROW(Memory_Failed); }
    else
    { Except_throw(&Memory_Failed, file, line); }
  }

  ptr = tmp;
  return ptr;
}

/* `file` and `line` are used only in the dev version. */
void
Memory_free(void* ptr, [[maybe_unused]] const char* file, [[maybe_unused]] int line)
{
  if (ptr) {
    free(ptr);
  }
}

#else
typedef int ISO_C_forbids_an_empty_translation_unit;
#endif  /* NDEBUG || MEMORY_USE_MALLOC */
