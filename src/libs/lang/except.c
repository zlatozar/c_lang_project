#include "lang/except.h"

#include <stdlib.h>      /* abort                        */
#include <stdio.h>       /* fprintf, stderr, fflush      */
#include <execinfo.h>    /* backtrace, backtrace_symbols */

#if defined(__linux__) && defined(DEBUG)

#define STACK_BUFF 64

static void
except_backtrace_(void)
{
  void* buffer[STACK_BUFF];

  /* Last two are not useful. */
  int size = backtrace(buffer, STACK_BUFF) - 2;
  fprintf(stderr, "backtrace() stack:\n");

  char** names_str = backtrace_symbols(buffer, size);

  if (names_str == nullptr)
  { return; }

  /*
   * NOTE: In the stack trace number of next after the problem
   *       is returned.
   */
  for (int i = 0; i < size; i++) {
    char* line = names_str[i];
    fprintf(stderr, "[%d] %s\n", i, line);
  }

  fprintf(stderr,
          "To see stacktrace lines use: addr2line -pfCe <executable> <addresses>\n\n");

  free(names_str);
}

#endif  /* __linux__ && DEBUG */

/* ______________________________________________________________________________ */

/* Initialize exception stack before usage. */
Except_Frame* Except_stack = nullptr;

[[noreturn]] void
Except_throw(const Except_T* e, const char* file, int line)
{
  /* Not Require(e): a failed Require throws, and the thrower would call itself. */
  if (e == nullptr) {
    fprintf(stderr, "Null exception thrown at [%s: %d]. Aborting...\n", file, line);
    fflush(stderr);
    abort();
  }

  /* Check if this exception is handled. */
  Except_Frame* p = Except_stack;

  if (p == nullptr) {
    fprintf(stderr, "\n\nUncaught exception!");

    if (e->message)
    { fprintf(stderr, "  Message: '%s'.", e->message); }
    else
    { fprintf(stderr, "  at 0x%p", (void*)e); }

    if (file && line > 0)
    { fprintf(stderr, " Raised at [%s: %d]\n", file, line); }

#if defined(__linux__) && defined(DEBUG)
    except_backtrace_();
#else
    fprintf(stderr, "Aborting...\n");
#endif  /* __linux__ && DEBUG */
    fflush(stderr);

    abort();
  }

  p->file = file;
  p->line = line;
  p->exception = e;

  /* Wind exception stack. */
  Except_stack = Except_stack->prev;

  longjmp(p->env, Except_raised);
}
